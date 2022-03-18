#pragma once

#include <ros2_robot/RobotViewer.h>
#include <ros2_geomagic/geomagic_model.h>
#include <ros2_geomagic/wrapper.h>
#include <chrono>
#include <sofa/core/objectmodel/DataCallback.h>

namespace ros2::geomagic {

using namespace std::chrono_literals;
using namespace haptic::geomagic;

static sofa::type::Mat<4,4, GLdouble> getInitialTransform() {
    sofa::type::Mat<4,4, GLdouble> M;

    const sofa::type::Rigid transformOmni1(sofa::type::Vector3(0,0,0),sofa::type::Quatd(sofa::type::Vector3(1,0,0),-M_PI/2));
    const sofa::type::Rigid transformOmni2(sofa::type::Vector3(0,0,2.3483),sofa::type::Quatd(sofa::type::Vector3(0,0,1),-M_PI/2));
    const sofa::type::Rigid transformOmni3(sofa::type::Vector3(-16.8473,0,0),sofa::type::Quatd(sofa::type::Vector3(1,0,0),M_PI));

    const sofa::type::Rigid T = transformOmni1*transformOmni2*transformOmni3;
    T.writeOpenGlMatrix((double*) M.ptr());

    return M;
}

//change the axis of the omni
static const sofa::type::Mat<4,4, GLdouble> initialTransform = getInitialTransform();

class Geomagic_driver : public robot::RobotViewer<GeomagicModel> {
public:

    SOFA_CLASS(Geomagic_driver,SOFA_TEMPLATE(robot::RobotViewer,GeomagicModel));

    typedef sofa::type::Vec<GeomagicModel::size(),double> Joint;

    sofa::Data<unsigned> d_scheduler;
    sofa::Data<std::string> d_device;
    sofa::Data<Rigid> d_positionBase;
    sofa::Data<Quat> d_orientationTool;
    sofa::Data<double> d_scale;

    sofa::core::objectmodel::DataCallback c_scheduler;

    sofa::Data<Joint> d_joints;
    sofa::Data<Rigid> d_position;

    Geomagic_driver()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler"))
    , d_device(initData(&d_device, std::string("Default Device"), "device", "Device name"))
    , d_positionBase(initData(&d_positionBase, Rigid(), "positionBase", "Position Base"))
    , d_orientationTool(initData(&d_orientationTool, Quat(), "orientationTool", "Orientation Tool"))
    , d_scale(initData(&d_scale, 1.0, "scale", "Scale "))
    , d_joints(initData(&d_joints, Joint(), "joint", "Out joints"))
    , d_position(initData(&d_position, Rigid(), "position", "Out position")) {
        c_scheduler.addInput(&d_scheduler);
        c_scheduler.addCallback(std::bind(&Geomagic_driver::haptic_loop,this));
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
        //    hdEnable(HD_MAX_FORCE_CLAMPING);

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

//        for (unsigned i=0;i<6;i++) {
//            Rigid R = Rigid::getLinkTransformation(getModel()->getTheta(i),
//                                                   getModel()->getAlpha(i),
//                                                   getModel()->getOffset(i),
//                                                   getModel()->getLength(i),
//                                                   0);
//            double N[16];
//            R.writeOpenGlMatrix((double*)N);

//            std::cout << "DH " << i << " = [" << std::endl;
//            for (unsigned k=0;k<16;k++) {
//                std::cout << N[k] << " ";
//                if (k%4==3) std::cout << "," << std::endl;
//            }
//            std::cout << "]" << std::endl << std::endl;;
//        }

        updatePositionData();
    }



    void draw(const sofa::core::visual::VisualParams * flag) override {
        glPushMatrix();

            sofa::type::Mat<4,4, GLdouble> M;
            d_positionBase.getValue().writeOpenGlMatrix((double*) M.ptr());
            glMultMatrixd((double*) M.ptr());

            //scale the omni
            glScaled(d_scale.getValue(),d_scale.getValue(),d_scale.getValue());
            //change the initial frame of the omni
            glMultMatrixd((double*) initialTransform.ptr());

            robot::RobotViewer<GeomagicModel>::draw(flag);

        glPopMatrix();

//        glDisable(GL_LIGHTING);
//        glDisable(GL_DEPTH);
        glPointSize(10);
        sofa::type::Vector3 P = d_position.getValue().getCenter();
        sofa::type::Vector3 X = d_position.getValue().getOrientation().rotate(sofa::type::Vector3(d_scale.getValue()*10,0,0));
        sofa::type::Vector3 Y = d_position.getValue().getOrientation().rotate(sofa::type::Vector3(0,d_scale.getValue()*10,0));
        sofa::type::Vector3 Z = d_position.getValue().getOrientation().rotate(sofa::type::Vector3(0,0,d_scale.getValue()*10));

        glLineWidth(1);
        glBegin(GL_LINES);
            glColor3d(1,0,0);
            glVertex3d(P[0],     P[1],     P[2]);
            glVertex3d(P[0]+X[0],P[1]+X[1],P[2]+X[2]);
            glColor3d(0,1,0);
            glVertex3d(P[0],     P[1],     P[2]);
            glVertex3d(P[0]+Y[0],P[1]+Y[1],P[2]+Y[2]);
            glColor3d(0,0,1);
            glVertex3d(P[0],     P[1],     P[2]);
            glVertex3d(P[0]+Z[0],P[1]+Z[1],P[2]+Z[2]);
        glEnd();

//        glEnable(GL_DEPTH);

    }

    static HDCallbackCode copyDeviceDataCallback(void * pUserData)
    {
        Geomagic_driver * driver = (Geomagic_driver * ) pUserData;
        driver->m_simuData = driver->m_omniData;
        return HD_CALLBACK_DONE;
    }


    static HDCallbackCode stateCallback(void * userData) {
        HDErrorInfo error;
        Geomagic_driver * driver = (Geomagic_driver * ) userData;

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

//        if (driver->m_forceFeedback) {
//            Vector3 currentForce;
//            Vector3 pos(driver->m_omniData.transform[12+0]*0.1,driver->m_omniData.transform[12+1]*0.1,driver->m_omniData.transform[12+2]*0.1);
//            Vector3 pos_in_world = driver->d_positionBase.getValue() + driver->d_orientationBase.getValue().rotate(pos*driver->d_scale.getValue());
//            driver->m_forceFeedback->computeForce(pos_in_world[0],pos_in_world[1],pos_in_world[2], 0, 0, 0, 0, currentForce[0], currentForce[1], currentForce[2]);
//            Vector3 force_in_omni = driver->d_orientationBase.getValue().inverseRotate(currentForce)  * driver->d_forceScale.getValue();

//            double omni_force[3];
//            omni_force[0] = force_in_omni[0];
//            omni_force[1] = force_in_omni[1];
//            omni_force[2] = force_in_omni[2];

//            hdSetDoublev(HD_CURRENT_FORCE, omni_force);
//        }

        hdEndFrame(driver->m_hHD);
//        semaphore.post();

        return HD_CALLBACK_CONTINUE;
    }

    const Joint & getJoints() const override { return d_joints.getValue(); }


    void haptic_loop() {
        hdScheduleSynchronous(copyDeviceDataCallback, this, HD_DEFAULT_SCHEDULER_PRIORITY);
        updatePositionData();
    }

    void updatePositionData() {
        //copy angle
        Joint & joints = *d_joints.beginEdit();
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

        sofa::type::Mat3x3d M(sofa::type::Mat3x3d::Line(m_simuData.transform[0], m_simuData.transform[4], m_simuData.transform[8]),
                              sofa::type::Mat3x3d::Line(m_simuData.transform[1], m_simuData.transform[5], m_simuData.transform[9]),
                              sofa::type::Mat3x3d::Line(m_simuData.transform[2], m_simuData.transform[6], m_simuData.transform[10]));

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
    }

private:
    HHD m_hHD;
    HDSchedulerHandle m_hStateHandle;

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
