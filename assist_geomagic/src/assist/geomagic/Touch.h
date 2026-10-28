#pragma once

#include <assist/haptics/Haptic.h>

#include <HD/hd.h>
#include <HDU/hdu.h>
#include <HDU/hduError.h>
#include <HDU/hduVector.h>

namespace assist::geomagic {

class Touch : public haptics::Haptic {
    struct OmniData {
        HDdouble angle1[3];
        HDdouble angle2[3];
        HDdouble transform[16];

        HDdouble pos[3];

        Vec3d position;
        Quat orientation;

        int buttonState;
    } m_data;

    HHD m_hHD;
    HDSchedulerHandle m_hStateHandle;

public:
    Params< std::string > p_deviceName;
    Params<bool> p_button1;
    Params<bool> p_button2;
    Params<Vec3d> p_tmp;

    Touch() 
        : p_deviceName(_init(std::string("Default Device"), "device_name", "Name of the Geomagic"))
        , p_button1(_init("button1", "True if button pressed"))
        , p_button2(_init("button2", "True if button pressed"))
        , p_tmp(_init("tmp", ""))
    {
        if (!init_geomagic()) std::cerr << "Couldn't initialize geomagic haptic interface\n";
    }

    double getJointAngle(size_t i) const { return m_data.angle1[i % 3]; }
    double getGimbleAngle(size_t i) const { return m_data.angle2[i % 3]; }

    double get_world_scale() const override { return p_scale.getValue() / 300; }
    Quatd get_world_tool_orientation() const override { return Quat(0, 0.707107, 0, 0.707107) * p_tool_orientation.getValue(); }

private:
    static HDCallbackCode asyncCallback(void * param) {
        HDErrorInfo error;

        Touch * geomagic = reinterpret_cast<Touch*>(param);
        // Cannot use geomagic->wait_if_paused(); since a return value is expected not to lock the thread.. Important at startup
        if(geomagic->m_pause_required) {
            geomagic->m_pause_granted = true;
            geomagic->m_pause_granted.notify_all();
            return HD_CALLBACK_CONTINUE;
        }
        geomagic->m_pause_granted = false;
        
        hdMakeCurrentDevice(geomagic->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError())) {
            printError(&error, "erreur avec le device Default PHANToM");
            return HD_CALLBACK_CONTINUE;
        }

        hdBeginFrame(geomagic->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError())) {
            printError(&error, "erreur avec le device Default PHANToM");
            return HD_CALLBACK_CONTINUE;
        }

        hdGetIntegerv(HD_CURRENT_BUTTONS, &geomagic->m_data.buttonState);
        hdGetDoublev(HD_CURRENT_TRANSFORM, geomagic->m_data.transform);

        //angles
        Vec3d joint, gimbal;
        hdGetDoublev(HD_CURRENT_JOINT_ANGLES, joint.data());
        hdGetDoublev(HD_CURRENT_GIMBAL_ANGLES, gimbal.data());
        
        geomagic->m_data.angle1[0] = joint[0];
        geomagic->m_data.angle1[1] = joint[1];
        geomagic->m_data.angle1[2] = -(M_PI/2)+joint[2]-joint[1];
        geomagic->m_data.angle2[0] = -(M_PI/2)-gimbal[0];
        geomagic->m_data.angle2[1] = gimbal[1];
        geomagic->m_data.angle2[2] = -(M_PI/2)-gimbal[2];

        geomagic->update();

        hdEndFrame(geomagic->m_hHD);


        geomagic->ev_step.notify_event(geomagic->get_dt());

        return HD_CALLBACK_CONTINUE;
    }

    static void printError(const HDErrorInfo *error, const char *message) {
        std::cerr << hdGetErrorString(error->errorCode) << std::endl;
        std::cerr << "HHD: "<< error->hHD << std::endl;
        std::cerr << "Error Code: "<< error->hHD << std::endl;
        std::cerr << "Internal Error Code: "<< error->internalErrorCode<<std::endl;
        std::cerr << "Message: " << message << std::endl;
    }

    bool init_geomagic() {
        HDErrorInfo error;

        m_hStateHandle = HD_INVALID_HANDLE;
        m_hHD = hdInitDevice(p_deviceName.getValue().c_str());

        if (HD_DEVICE_ERROR(error = hdGetError())) {
            printError(&error, "erreur avec le device Default PHANToM");
            return false;
        }

        hdMakeCurrentDevice(m_hHD);
        hdEnable(HD_FORCE_OUTPUT);

        if (HD_DEVICE_ERROR(error = hdGetError())) {
            printError(&error, "erreur avec le device Default PHANToM");
            return false;
        }

        m_hStateHandle = hdScheduleAsynchronous(asyncCallback, this, HD_DEFAULT_SCHEDULER_PRIORITY);

        if (HD_DEVICE_ERROR(error = hdGetError())) {
            printError(&error, "erreur avec le device Default PHANToM");
            return false;
        }

        hdStartScheduler();
        if (HD_DEVICE_ERROR(error = hdGetError())) {
            std::cout<<"[NewOmni] Failed to start the scheduler"<<std::endl;
            m_hStateHandle = HD_INVALID_HANDLE;

            return false;
        }

        return true;
    }

    void update() {
        auto & end_effector = d_end_effector.beginEdit();

        auto & pos = end_effector.getCenter();
        // end effector's position corrected to match mesh
        pos = Vec3d(m_data.transform[12], m_data.transform[13], m_data.transform[14]);

        Mat3x3d mrot(Mat3x3d::Line(m_data.transform[0], m_data.transform[4], m_data.transform[8]),
                     Mat3x3d::Line(m_data.transform[1], m_data.transform[5], m_data.transform[9]),
                     Mat3x3d::Line(m_data.transform[2], m_data.transform[6], m_data.transform[10]));
        Quat& orientation = end_effector.getOrientation();
        orientation.fromMatrix(mrot);

        set_local_end_effector(pos, orientation);
        
        d_end_effector.endEdit();

        if(d_force.isConnected()) {
            Vector3 force_in_omni = d_force.getValue();
            get_real_force(force_in_omni);
            hdSetDoublev(HD_CURRENT_FORCE, force_in_omni.data());
        }

        p_button1.setValue(m_data.buttonState & HD_DEVICE_BUTTON_1);
        p_button2.setValue(m_data.buttonState & HD_DEVICE_BUTTON_2);
    }
};

} // namespace assist::asyncneedle
