#pragma once

#include <assist/core/helper/Scheduler.h>

#include <assist/haptics/Haptic.h>
#include <assist/robot/Robot.h>
#include <assist/robot/models/ProductOfExponentials.h>

#include <HD/hd.h>

#include <iostream>
#include <string>
#include <vector>

namespace assist::haptics::geomagic {

class Touch : public Haptic, public robot::Robot {
public:
    Params<std::string> p_deviceName;
    Params<bool> p_button1;
    Params<bool> p_button2;

    Touch()
        : p_deviceName(_init(std::string("Default Device"), "device_name", "Name of the Geomagic, should match the one given in the Touch_AdvancedConfig tool."))
        , p_button1(_init(false, "button1", "The button near the tip of the stylus. True when pressed"))
        , p_button2(_init(false, "button2", "The button near the rear of the stylus. True when pressed"))
    {
        p_deviceName.add_callback([this]() {
            close_geomagic();
            open_geomagic();
        });
        core::helper::Scheduler::addCleanup(this, [this]() { close_geomagic(); });
    }

    void init() override {
        Haptic::init();
        if (!m_openTried) open_geomagic();}   // already tried if the scene gave device_name

    ~Touch() override { 
        core::helper::Scheduler::removeCleanup(this);
        close_geomagic(); }

    // the driver gives milimeters, the Assist haptic convention want centimeters
    double get_world_scale() const override { return p_scale.getValue() * 0.1; }
    // Quatd get_world_tool_orientation() const override { return Quat(0, 0.707107, 0, 0.707107) * p_tool_orientation.getValue(); }

    haptics::ProductOfExponentialsBase const& get_model() const override { return m_model; }

private:
    HHD m_hHD = HD_INVALID_HANDLE;
    HDSchedulerHandle m_hStateHandle = HD_INVALID_HANDLE;
    bool m_openTried = false;
    inline static int s_openDevices = 0;    // the scheduler of the driver is shared by all the devices
    inline static constexpr ProductOfExponentials<6> m_model = ProductOfExponentials<6>({ 
            PoEBase::Joint{{-2.497909006e-09, -1, 3.109460099e-09}, {-6.408223689e-07, -5.234776381e-07, -168.3499997}},
            PoEBase::Joint{{-0.9996300477, 8.726720702e-10, 0.02719867218}, {-6.09569704e-07, 23.34999958, -168.3499993}},
            PoEBase::Joint{{-0.9996300477, -2.25771741e-09, 0.02719867211}, {3.626692026, 24.91651509, -35.05853125}},
            PoEBase::Joint{{0.02719864378, 0.001153344454, 0.9996293831}, {3.626692062, 24.91651563, -35.05853125}},
            PoEBase::Joint{{-0.003909239161, -0.9999915649, 0.001260132262}, {7.253631522, 25.07031471, 98.24204696}},
            PoEBase::Joint{{-0.9977928412, 0.003984173434, 0.066284029}, {7.253631545, 25.07031458, 98.24204731}},
        },  Rigid{{7.253631046, 25.07031458, 98.24204707}, {0.6832406697, -0.006339577309, -0.7301555606, 0.003859241136}},
        {1, 0, 0, 0, 0, 0,   0, 1, 0, 0, 0, 0,   0, -1, 1, 0, 0, 0,   0, 0, 0, -1, 0, 0,  0, 0, 0, 0, 1, 0,   0, 0, 0, 0, 0, -1},
        {0.027202021476003355, -0.011747673314039333, -1.5602020090030568, -1.5668542467379132, 0.03913542856032643, -1.5840972948206962}
    );

    static void printError(const HDErrorInfo & error, std::string const& message) {
        std::cerr << "[Touch] " << message << ": " << hdGetErrorString(error.errorCode)
                  << " (internal code " << error.internalErrorCode << ")" << std::endl;
    }

    void open_geomagic() {
        m_openTried = true;
        if (m_hHD != HD_INVALID_HANDLE) return;
        if (!init_geomagic()) std::cerr << "[Touch] Couldn't initialize the device '" << p_deviceName.getValue() << "'" << std::endl;
    }

    bool init_geomagic() {
        auto & joints = d_joints.beginEdit();
        joints.resize(6, 0.0);
        d_joints.endEdit();

        HDErrorInfo error;
        if (s_openDevices > 0) hdStopScheduler();   // stopped while a device is opened
        m_hHD = hdInitDevice(p_deviceName.getValue().c_str());
        if (HD_DEVICE_ERROR(error = hdGetError())) {
            printError(error, "Couldn't initialize the Touch device");
            m_hHD = HD_INVALID_HANDLE;
            if (s_openDevices > 0) hdStartScheduler();
            return false;
        }
        s_openDevices++;

        hdMakeCurrentDevice(m_hHD);
        hdEnable(HD_FORCE_OUTPUT);
        m_hStateHandle = hdScheduleAsynchronous(asyncCallback, this, HD_DEFAULT_SCHEDULER_PRIORITY);
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "Couldn't assign the async callback function"); close_geomagic(); return false; }

        hdStartScheduler();
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "Couldn't start the scheduler"); return false; }

        return true;
    }

    void close_geomagic() {
        set_pause(true);
        if (m_hHD == HD_INVALID_HANDLE) return;
        hdStopScheduler();
        if (m_hStateHandle != HD_INVALID_HANDLE) hdUnschedule(m_hStateHandle);
        hdDisableDevice(m_hHD);
        m_hStateHandle = HD_INVALID_HANDLE;
        m_hHD = HD_INVALID_HANDLE;
        if (--s_openDevices > 0) hdStartScheduler();
    }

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
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, self->p_deviceName.getValue() + " failed to activate"); return HD_CALLBACK_CONTINUE; }
        hdBeginFrame(self->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError())) { printError(error, "Couldn't start the frame"); return HD_CALLBACK_CONTINUE; }

        HDdouble transform[16], joints[6];
        HDint buttons = 0;
        hdGetDoublev(HD_CURRENT_TRANSFORM, transform);
        hdGetDoublev(HD_CURRENT_JOINT_ANGLES, joints);
        hdGetDoublev(HD_CURRENT_GIMBAL_ANGLES, joints + 3);
        hdGetIntegerv(HD_CURRENT_BUTTONS, &buttons);
        self->update(transform, joints, buttons);
        hdEndFrame(self->m_hHD);

        if (HD_DEVICE_ERROR(error = hdGetError())) printError(error, "servo loop");

        // self->ev_step.notify_event(self->get_dt());
        return HD_CALLBACK_CONTINUE;
    }

    void update(const HDdouble * T, const HDdouble * q, HDint buttons) {
        Mat3x3d R(Mat3x3d::Line(T[0], T[4], T[8]), Mat3x3d::Line(T[1], T[5], T[9]), Mat3x3d::Line(T[2], T[6], T[10]));
        Quat o;
        o.fromMatrix(R);
        o.normalize();

        set_local_end_effector(Vec3d(T[12], T[13], T[14]), o);

        if (d_force.isConnected()) {
            Vector3 force_in_omni = d_force.getValue();
            get_real_force(force_in_omni);
            hdSetDoublev(HD_CURRENT_FORCE, force_in_omni.data());
        }

        auto & joints = d_joints.beginEdit();
        joints = m_model.thetas(q, 6);
        d_joints.endEdit();

        p_button1.setValue(buttons & HD_DEVICE_BUTTON_1);
        p_button2.setValue(buttons & HD_DEVICE_BUTTON_2);
    }
};

} // namespace assist::geomagic
