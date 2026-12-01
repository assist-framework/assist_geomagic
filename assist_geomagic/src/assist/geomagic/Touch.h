#pragma once

#include <assist/core/helper/Scheduler.h>

#include <assist/haptics/Haptic.h>
#include <assist/robot/Robot.h>
#include <assist/geomagic/TouchModel.h>

#include <HD/hd.h>

#include <iostream>
#include <string>
#include <vector>

namespace assist::haptics::geomagic {

class Touch : public Haptic, public robot::Robot {
    std::mutex m_sync_data;
    HHD m_hHD = HD_INVALID_HANDLE;
    HDSchedulerHandle m_hStateHandle = HD_INVALID_HANDLE;

    Rigid m_buffered_end_effector;
    std::vector<double> m_buffered_joints;
    bool m_buffered_button[2];
    Vec3d m_buffered_forces;

public:
    Params<std::string> p_deviceName;
    Params<bool> p_button1;
    Params<bool> p_button2;

    Touch(std::string && device_name = "Default Device")
        : m_buffered_button(false)
        , p_deviceName(_init(std::forward<std::string>(device_name), "device_name", "Name of the Geomagic, should match the one given in the Touch_AdvancedConfig tool."))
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
        Robot::init();
        open_geomagic();
    }

    ~Touch() override { 
        core::helper::Scheduler::removeCleanup(this);
        close_geomagic(); }

    // the driver gives milimeters, the Assist haptic convention want centimeters
    double get_world_scale() const override { return p_scale.getValue() * 0.1; }
    Quatd get_world_tool_orientation() const override { return Quat(0, 0.707107, 0, 0.707107) * p_tool_orientation.getValue(); }

    haptics::ProductOfExponentialsBase const& get_model() const override { return TouchModel; }

    void on_signal(core::RTEvent*) override {
        std::scoped_lock<std::mutex> lock(m_sync_data);

        d_end_effector.setValue(m_buffered_end_effector);

        auto & joints = d_joints.beginEdit();
        std::swap(joints, m_buffered_joints);
        d_joints.endEdit();

        p_button1.setValue(m_buffered_button[0]);
        p_button2.setValue(m_buffered_button[1]);

        if (d_force.isConnected()) {
            m_buffered_forces = d_force.getValue();
            transform_force(m_buffered_forces);
        }
    }

private:
    inline static int s_openDevices = 0;    // the scheduler of the driver is shared by all the devices

    static void printError(const HDErrorInfo & error, std::string const& message) {
        std::cerr << "[Touch] " << message << ": " << hdGetErrorString(error.errorCode)
                  << " (internal code " << error.internalErrorCode << ")" << std::endl;
    }

    void open_geomagic() {
        if (m_hHD != HD_INVALID_HANDLE) return;
        if (!init_geomagic()) std::cerr << "[Touch] Couldn't initialize the device '" << p_deviceName.getValue() << "'" << std::endl;
    }

    bool init_geomagic() {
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
        self->update_state(transform, joints, buttons);
        hdEndFrame(self->m_hHD);

        if (HD_DEVICE_ERROR(error = hdGetError())) printError(error, "servo loop");

        return HD_CALLBACK_CONTINUE;
    }

    void update_state(const HDdouble * T, const HDdouble * q, HDint buttons) {
        Mat3x3d R(Mat3x3d::Line(T[0], T[4], T[8]), Mat3x3d::Line(T[1], T[5], T[9]), Mat3x3d::Line(T[2], T[6], T[10]));
        Quat orientation;
        orientation.fromMatrix(R);
        orientation.normalize();

        {
            std::scoped_lock<std::mutex> lock(m_sync_data);

            m_buffered_button[0] = buttons & HD_DEVICE_BUTTON_1;
            m_buffered_button[1] = buttons & HD_DEVICE_BUTTON_2;
            m_buffered_joints = TouchModel.thetas(q, 6);
            transform_end_effector(m_buffered_end_effector, Vec3d(T[12], T[13], T[14]), orientation);
            if (d_force.isConnected())
                hdSetDoublev(HD_CURRENT_FORCE, m_buffered_forces.data());
        }        
    }
};

} // namespace assist::geomagic
