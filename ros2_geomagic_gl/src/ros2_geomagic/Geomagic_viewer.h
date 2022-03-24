#pragma once

#include <GL/gl.h>
#include <sofa/core/visual/VisualModel.h>
#include <sofa/type/RigidTypes.h>
#include <sofa/core/objectmodel/DataCallback.h>
#include <ros2_robot/RobotViewer.h>
#include <ros2_geomagic/Geomagic_driver.h>
#include <ros2_geomagic/geomagic_meshes.h>

namespace ros2::geomagic {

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

class GeomagicViewer : public ros2::robot::RobotViewer<Geomagic_driver,GeomagicMeshes> {
public:
    typedef typename Geomagic_driver::MODEL MODEL;

    typedef sofa::type::Vec<MODEL::size(),double> Joint;
    typedef sofa::type::Vec<6,bool> TargetDof;
    typedef sofa::type::Vec<MODEL::size(),bool> JointDof;

    typedef sofa::type::Vector3 Vector3;
    typedef sofa::type::Rigid3dTypes Rigid;
    typedef sofa::type::Quatd Quat;
    typedef sofa::type::Mat3x3d Matrix3d;

    sofa::Data<bool> d_active;

    GeomagicViewer(Geomagic_driver * robot)
    : ros2::robot::RobotViewer<Geomagic_driver,GeomagicMeshes>(robot)
    , d_active(initData(&d_active, true, "active","Activate drawing")) {}

    void draw(Geomagic_driver * robot, const sofa::core::visual::VisualParams * flag) override {
        if (d_active.getValue()) {

        glPushMatrix();

            sofa::type::Mat<4,4, GLdouble> M;
            robot->d_positionBase.getValue().writeOpenGlMatrix((double*) M.ptr());
            glMultMatrixd((double*) M.ptr());

            //scale the omni
            glScaled(robot->d_scale.getValue(),robot->d_scale.getValue(),robot->d_scale.getValue());

            //change the initial frame of the omni
            glMultMatrixd((double*) initialTransform.ptr());

            ros2::robot::RobotViewer<Geomagic_driver,GeomagicMeshes>::draw(robot,flag);

        glPopMatrix();
        }

//        glDisable(GL_LIGHTING);
//        glDisable(GL_DEPTH);
        glPointSize(10);
        sofa::type::Vector3 P = robot->d_position.getValue().getCenter();
        sofa::type::Vector3 X = robot->d_position.getValue().getOrientation().rotate(sofa::type::Vector3(robot->d_scale.getValue()*10,0,0));
        sofa::type::Vector3 Y = robot->d_position.getValue().getOrientation().rotate(sofa::type::Vector3(0,robot->d_scale.getValue()*10,0));
        sofa::type::Vector3 Z = robot->d_position.getValue().getOrientation().rotate(sofa::type::Vector3(0,0,robot->d_scale.getValue()*10));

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


};

}
