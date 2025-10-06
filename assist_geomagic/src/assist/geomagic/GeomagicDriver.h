#pragma once

#include <climits>
#include <assist/geomagic/wrapper.h>
#include <assist/geomagic/GeomagicForceFeedback.h>
#include <assist/geomagic/geomagic_model.h>
#include <assist/core/model/nodes/TaskNode.h>

namespace assist::geomagic {

using namespace std::chrono_literals;

class Geomagic_Driver : public core::TaskNode {
public:
    typedef GeomagicModel MODEL;
    typedef Vec<GeomagicModel::size(),double> Joint;

    Params<std::string> d_device;
    Params<Rigid> d_positionBase;
    Params<Quat> d_orientationTool;
    Params<double> d_scale;
    Params<Joint> d_joints;
    Params<double> d_forceScale;
    Params<double> d_max_DeviceForce;

    DataLinkIn<GeomagicForceFeedback> d_force_feedback;
    DataOut<Rigid> d_position;
    DataOut<bool> d_button1;
    DataOut<bool> d_button2;

    struct KalmanFilter {
        double q;  // Process noise covariance
        double r;  // Measurement noise covariance
        double x;  // Value
        double p;  // Estimation error covariance
        double k;  // Kalman gain

        KalmanFilter(double q_, double r_, double initial_value = 0.0)
            : q(q_), r(r_), x(initial_value), p(1.0), k(0.0) {}

        double update(double measurement) {
            // Prediction update
            p += q;

            // Measurement update
            k = p / (p + r);
            x += k * (measurement - x);
            p *= (1 - k);

            return x;
        }
    };


    Geomagic_Driver()
    : d_device(_init(std::string("Default Device"), "device", "Device name"))
    , d_positionBase(_init(Rigid(), "positionBase", "Position Base"))
    , d_orientationTool(_init(Quat(), "orientationTool", "Orientation Tool"))
    , d_scale(_init(1.0, "scale", "Scale "))
    , d_joints(_init(Joint(), "joint", "Out joints"))
    , d_forceScale(_init(1.0, "forceScale", "Force scale"))
    , d_max_DeviceForce(_init(0.0,"max_device_force", "Maximum force applied on device"))
    , d_force_feedback(_init("force_feedback", "Link to ForceFeedback"))
    , d_position(_init(Rigid(), "position", "Out position"))
    , d_button1(_init("button1", "Button 1"))
    , d_button2(_init("button2", "Button 1"))
    , kfX(0.01, 0.1)
    , kfY(0.01, 0.1)
    , kfZ(0.01, 0.1)
    {
        m_hStateHandle = HD_INVALID_HANDLE;


    }

    virtual ~Geomagic_Driver() {
        if (m_hStateHandle == HD_INVALID_HANDLE) return;

        hdUnschedule(m_hStateHandle);
        hdStopScheduler();
        hdDisableDevice(m_hHD);
    }

    void init() {
        HDErrorInfo error;

        m_hStateHandle = HD_INVALID_HANDLE;
        m_hHD = hdInitDevice(d_device.getValue().c_str());

        if (HD_DEVICE_ERROR(error = hdGetError())) {
            std::cerr << "[NewOmni] Failed to initialize the device called " << d_device.getValue() << std::endl;
            return;
        }

        hdMakeCurrentDevice(m_hHD);
        hdEnable(HD_FORCE_OUTPUT);

        m_hStateHandle = hdScheduleAsynchronous( stateCallback, this, HD_DEFAULT_SCHEDULER_PRIORITY);

        if (HD_DEVICE_ERROR(error = hdGetError())) {
            std::cerr << "erreur avec le device Default PHANToM" << std::endl;
            return;
        }

        hdStartScheduler();

        if (HD_DEVICE_ERROR(error = hdGetError())) {
            std::cout<<"[NewOmni] Failed to start the scheduler"<<std::endl;
            m_hStateHandle = HD_INVALID_HANDLE;
            return;
        }

        updatePositionData();
        assist::core::helper::Scheduler::addScheduler(this,"geomagic",[this](){ haptic_loop(); },0);
    }

    static HDCallbackCode copyDeviceDataCallback(void * pUserData)
    {
        Geomagic_Driver * driver = (Geomagic_Driver * ) pUserData;
        driver->m_simuData = driver->m_omniData;
        return HD_CALLBACK_DONE;
    }


    static HDCallbackCode stateCallback(void * userData) {
        HDErrorInfo error;
        Geomagic_Driver * driver = (Geomagic_Driver * ) userData;

//        semaphore.wait();
        hdMakeCurrentDevice(driver->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError()))
        {
//            semaphore.post();
            return HD_CALLBACK_CONTINUE;
        }

        hdBeginFrame(driver->m_hHD);
        if (HD_DEVICE_ERROR(error = hdGetError()))
        {
//            semaphore.post();
            return HD_CALLBACK_CONTINUE;
        }

        hdGetIntegerv(HD_CURRENT_BUTTONS, &driver->m_omniData.buttonState);
        hdGetDoublev(HD_CURRENT_TRANSFORM, driver->m_omniData.transform);

        //angles
        hdGetDoublev(HD_CURRENT_JOINT_ANGLES,driver->m_omniData.angle1);
        hdGetDoublev(HD_CURRENT_GIMBAL_ANGLES,driver->m_omniData.angle2);

        if (driver->d_force_feedback.isConnected()) {
            Vector3 currentForce;
            Vector3 pos(driver->m_omniData.transform[12+0]*0.1,driver->m_omniData.transform[12+1]*0.1,driver->m_omniData.transform[12+2]*0.1);
            Vector3 pos_in_world = driver->d_positionBase.getValue().getCenter() + driver->d_positionBase.getValue().getOrientation().rotate(pos*driver->d_scale.getValue());

            driver->d_force_feedback.getValue().computeForce(pos_in_world, Quat(0, 0, 0, 1), currentForce);

            Vector3 force_in_omni = driver->d_positionBase.getValue().getOrientation().inverseRotate(currentForce)  * driver->d_forceScale.getValue();


            // Après ton calcul de force_in_omni
//            Vector3 filteredForce;
            force_in_omni[0] = driver->kfX.update(force_in_omni[0]);
            force_in_omni[1] = driver->kfY.update(force_in_omni[1]);
            force_in_omni[2] = driver->kfZ.update(force_in_omni[2]);

            double m = driver->d_max_DeviceForce.getValue();
            if (m>0.0) {
                //Normalize force is it's too strong
                double n = force_in_omni.norm();
                if (n>m) {
                    force_in_omni *= m / n;
                }
            }

            double omni_force[3];
            omni_force[0] = force_in_omni[0];
            omni_force[1] = force_in_omni[1];
            omni_force[2] = force_in_omni[2];

            hdSetDoublev(HD_CURRENT_FORCE, omni_force);
        }

        hdEndFrame(driver->m_hHD);
//        semaphore.post();

        return HD_CALLBACK_CONTINUE;
    }

    const Joint & getJoints() const { return d_joints.getValue(); }

    void haptic_loop() {
        hdScheduleSynchronous(copyDeviceDataCallback, this, HD_DEFAULT_SCHEDULER_PRIORITY);
        updatePositionData();
    }

    void updatePositionData() {
        //copy angle
        Joint & joints = d_joints.beginEdit();
        joints[0] =  m_simuData.angle1[0];
        joints[1] =  m_simuData.angle1[1];
        joints[2] =  -(M_PI/2)+m_simuData.angle1[2]-m_simuData.angle1[1];
        joints[3] =  -(M_PI/2)-m_simuData.angle2[0];
        joints[4] =  m_simuData.angle2[1];
        joints[5] =  -(M_PI/2)-m_simuData.angle2[2];
        d_joints.endEdit();

        Vector3 position;

        //copy the position of the tool
        position[0] = m_simuData.transform[12+0] * 0.1;
        position[1] = m_simuData.transform[12+1] * 0.1;
        position[2] = m_simuData.transform[12+2] * 0.1;

        Mat3x3d M(Mat3x3d::Line(m_simuData.transform[0], m_simuData.transform[4], m_simuData.transform[8]),
                  Mat3x3d::Line(m_simuData.transform[1], m_simuData.transform[5], m_simuData.transform[9]),
                  Mat3x3d::Line(m_simuData.transform[2], m_simuData.transform[6], m_simuData.transform[10]));

        Quat orientation;
        orientation.fromMatrix(M);


        const Vector3 & positionBase = d_positionBase.getValue().getCenter();
        const Quat & orientationBase = d_positionBase.getValue().getOrientation();
        const Quat & orientationTool = d_orientationTool.getValue();
        const double & scale = d_scale.getValue();

        //compute the position of the tool (according to positionbase, orientation base and the scale
        Rigid posDevice;
        posDevice.getCenter() = positionBase + orientationBase.rotate(position*scale);
        posDevice.getOrientation() = orientationBase * orientation * orientationTool;

        d_position.setValue(posDevice);

        //copy button state
        d_button1.setValue(m_simuData.buttonState & HD_DEVICE_BUTTON_1);
        d_button2.setValue(m_simuData.buttonState & HD_DEVICE_BUTTON_2);
    }

private:
    HHD m_hHD;
    HDSchedulerHandle m_hStateHandle;
    KalmanFilter kfX;
    KalmanFilter kfY;
    KalmanFilter kfZ;

    //These data are written by the omni they cnnot be accessed in the simulation loop
    struct OmniData
    {
        HDdouble angle1[3];
        HDdouble angle2[3];
        HDdouble transform[16];
        int buttonState;
    };

    OmniData m_simuData,m_omniData;
};

}
