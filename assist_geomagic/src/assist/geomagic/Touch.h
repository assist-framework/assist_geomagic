#pragma once

#include <assist/haptics/Haptic.h>
#include <assist/haptics/ProductOfExponentials.h>

#include <HD/hd.h>

#include <iostream>
#include <mutex>
#include <string>
#include <vector>

namespace assist::geomagic {

/*!
* \class Touch
* \brief Geomagic Touch (OpenHaptics)
*
* The measures, the kinematic model and the world are kept separate; the meshes only belong to the 3D view
* (plugin assist_geomagic_gl).
* - Measures of the driver (servo thread, 1 kHz): raw angles q = (j0 j1 j2 g0 g1 g2) (`joints`), buttons, pose of the
*   TCP computed by the driver (HD_CURRENT_TRANSFORM: centre of the gimbal, mm, frame of the driver), no offset.
* - Model: product of exponentials of the raw angles (`model`, `joint_mapping`), identified on the device of the lab
*   (6000 poses: identical to the pose of the driver). Gives the frame of each body for the meshes.
* - World (Haptic): end_effector = base_position + base_orientation * (scale * 0.1 * TCP): the driver gives mm, the
*   world of Assist is in cm; `scale` is a pure amplification (1: real size).
*/
class Touch : public haptics::Haptic {
public:
    // model identified on the Touch of the lab (29/10/2026): mm, frame of the driver
    static constexpr const char * DEFAULT_MODEL =
        "6  R -2.497909006e-09 -1 3.109460099e-09 -6.408223689e-07 -5.234776381e-07 -168.3499997"
        "  R -0.9996300477 8.726720702e-10 0.02719867218 -6.09569704e-07 23.34999958 -168.3499993"
        "  R -0.9996300477 -2.25771741e-09 0.02719867211 3.626692026 24.91651509 -35.05853125"
        "  R 0.02719864378 0.001153344454 0.9996293831 3.626692062 24.91651563 -35.05853125"
        "  R -0.003909239161 -0.9999915649 0.001260132262 7.253631522 25.07031471 98.24204696"
        "  R -0.9977928412 0.003984173434 0.066284029 7.253631545 25.07031458 98.24204731"
        "  tool 7.253631046 25.07031458 98.24204707 0.6832406697 -0.006339577309 -0.7301555606 0.003859241136";
    // theta = A q + b: signs of the gimbal, parallelogram of the elbow (theta_2 = j2 - j1), offsets (rad)
    static constexpr const char * DEFAULT_MAPPING =
        "1 0 0 0 0 0   0 1 0 0 0 0   0 -1 1 0 0 0   0 0 0 -1 0 0   0 0 0 0 1 0   0 0 0 0 0 -1   "
        "0.027202021476003355 -0.011747673314039333 -1.5602020090030568 -1.5668542467379132 0.03913542856032643 -1.5840972948206962";

    Params<std::string> p_deviceName;
    Params<bool> p_button1;
    Params<bool> p_button2;
    Params<std::string> p_model;
    Params<std::string> p_jointMapping;

    Touch()
        : p_deviceName(_init(std::string("Default Device"), "device_name", "Name of the Geomagic"))
        , p_button1(_init(false, "button1", "True if button pressed"))
        , p_button2(_init(false, "button2", "True if button pressed"))
        , p_model(_init(std::string(DEFAULT_MODEL), "model", "Kinematic model: product of exponentials (mm, frame of the driver)"))
        , p_jointMapping(_init(std::string(DEFAULT_MAPPING), "joint_mapping", "theta = A q + b from the raw angles of the driver: A (6x6, row by row) then b (rad)"))
    {
        p_model.add_callback(std::bind(&Touch::modelChanged, this));
        p_jointMapping.add_callback(std::bind(&Touch::modelChanged, this));
        modelChanged();
        if (!init_geomagic()) std::cerr << "[Touch] Couldn't initialize the device '" << p_deviceName.getValue() << "'" << std::endl;
    }

    ~Touch() override {
        if (m_hStateHandle != HD_INVALID_HANDLE) hdUnschedule(m_hStateHandle);
        if (m_hHD != HD_INVALID_HANDLE) hdDisableDevice(m_hHD);
    }

    // the driver gives mm, the world of Assist is in cm
    double get_world_scale() const override { return p_scale.getValue() * 0.1; }
    Quatd get_world_tool_orientation() const override { return Quat(0, 0.707107, 0, 0.707107) * p_tool_orientation.getValue(); }

    // for the 3D view (GL thread): angles of the model and model, thread safe
    struct Display {
        bool valid = false;
        std::vector<double> theta;
        haptics::ProductOfExponentials model;
    };
    Display getDisplay() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_display;
    }

private:
    HHD m_hHD = HD_INVALID_HANDLE;
    HDSchedulerHandle m_hStateHandle = HD_INVALID_HANDLE;
    mutable std::mutex m_mutex;
    haptics::ProductOfExponentials m_model;   // m_mutex
    Display m_display;                         // m_mutex

    void modelChanged() {
        haptics::ProductOfExponentials model;
        if (!model.parseModel(p_model.getValue()) || model.size() != 6 || !model.parseMapping(p_jointMapping.getValue())) {
            std::cerr << "[Touch] Invalid model or joint mapping: the previous one is kept" << std::endl;
            return;
        }
        std::lock_guard<std::mutex> lock(m_mutex);
        m_model = model;
    }

    static void printError(const HDErrorInfo & error, const char * message) {
        std::cerr << "[Touch] " << message << ": " << hdGetErrorString(error.errorCode)
                  << " (internal code " << error.internalErrorCode << ")" << std::endl;
    }

    bool init_geomagic() {
        HDErrorInfo error;
        m_hHD = hdInitDevice(p_deviceName.getValue().c_str());
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "init"); m_hHD = HD_INVALID_HANDLE; return false; }
        hdMakeCurrentDevice(m_hHD);
        hdEnable(HD_FORCE_OUTPUT);
        m_hStateHandle = hdScheduleAsynchronous(asyncCallback, this, HD_DEFAULT_SCHEDULER_PRIORITY);
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "schedule"); return false; }
        hdStartScheduler();
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "scheduler"); return false; }
        return true;
    }

    // servo thread of the driver (1 kHz)
    static HDCallbackCode asyncCallback(void * param) {
        Touch * self = reinterpret_cast<Touch *>(param);
        // Cannot use wait_if_paused(): a return value is expected, the thread must not be locked
        if (self->m_pause_required) {
            self->m_pause_granted = true;
            self->m_pause_granted.notify_all();
            return HD_CALLBACK_CONTINUE;
        }
        self->m_pause_granted = false;

        HDErrorInfo error;
        hdMakeCurrentDevice(self->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "current device"); return HD_CALLBACK_CONTINUE; }
        hdBeginFrame(self->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "begin frame"); return HD_CALLBACK_CONTINUE; }

        HDdouble transform[16], joints[3], gimbal[3];
        HDint buttons = 0;
        hdGetDoublev(HD_CURRENT_TRANSFORM, transform);
        hdGetDoublev(HD_CURRENT_JOINT_ANGLES, joints);
        hdGetDoublev(HD_CURRENT_GIMBAL_ANGLES, gimbal);
        hdGetIntegerv(HD_CURRENT_BUTTONS, &buttons);
        self->update(transform, joints, gimbal, buttons);
        hdEndFrame(self->m_hHD);

        if (HD_DEVICE_ERROR(error = hdGetError())) printError(error, "servo loop");

        self->ev_step.notify_event(self->get_dt());
        return HD_CALLBACK_CONTINUE;
    }

    void update(const HDdouble * T, const HDdouble * joints, const HDdouble * gimbal, HDint buttons) {
        const std::vector<double> q{joints[0], joints[1], joints[2], gimbal[0], gimbal[1], gimbal[2]};

        haptics::ProductOfExponentials model;
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            model = m_model;
        }
        const std::vector<double> theta = model.thetas(q);

        // TCP, frame of the driver (mm): pose of the driver (column-major 4x4)
        Mat3x3d R(Mat3x3d::Line(T[0], T[4], T[8]), Mat3x3d::Line(T[1], T[5], T[9]), Mat3x3d::Line(T[2], T[6], T[10]));
        Quat o;
        o.fromMatrix(R);
        o.normalize();
        const Rigid tcp(Vec3d(T[12], T[13], T[14]), o);

        set_local_end_effector(tcp.getCenter(), tcp.getOrientation());
        set_joints(q);

        if (d_force.isConnected()) {
            Vector3 force_in_omni = d_force.getValue();
            get_real_force(force_in_omni);
            hdSetDoublev(HD_CURRENT_FORCE, force_in_omni.data());
        }

        p_button1.setValue(buttons & HD_DEVICE_BUTTON_1);
        p_button2.setValue(buttons & HD_DEVICE_BUTTON_2);

        std::lock_guard<std::mutex> lock(m_mutex);
        m_display.valid = true;
        m_display.theta = theta;
        m_display.model = model;
    }
};

} // namespace assist::geomagic
