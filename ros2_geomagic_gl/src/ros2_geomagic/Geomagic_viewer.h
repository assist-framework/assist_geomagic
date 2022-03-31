#pragma once

#include <GL/gl.h>
#include <ros2/flow/gl/VisualModel.h>
#include <ros2/flow/type/RigidTypes.h>
#include <ros2/flow/DataCallback.h>
#include <ros2_robot/RobotViewer.h>
#include <ros2_geomagic/Geomagic_driver.h>
#include <ros2_geomagic/geomagic_meshes.h>

namespace ros2::geomagic {

static flow::Mat<4,4, GLdouble> getInitialTransform() {
    flow::Mat<4,4, GLdouble> M;

    const flow::Rigid transformOmni1(Vector3(0,0,0),Quat(Vector3(1,0,0),-M_PI/2));
    const flow::Rigid transformOmni2(Vector3(0,0,2.3483),Quat(Vector3(0,0,1),-M_PI/2));
    const flow::Rigid transformOmni3(Vector3(-16.8473,0,0),Quat(Vector3(1,0,0),M_PI));

    const Rigid T = transformOmni1*transformOmni2*transformOmni3;
    T.writeOpenGlMatrix((double*) M.ptr());

    return M;
}

//change the axis of the omni
static const flow::Mat<4,4, GLdouble> initialTransform = getInitialTransform();

class GeomagicViewer : public ros2::robot::RobotViewer<Geomagic_driver,GeomagicMeshes> {
public:
    typedef typename Geomagic_driver::MODEL MODEL;

    typedef flow::Vec<MODEL::size(),double> Joint;
    typedef flow::Vec<6,bool> TargetDof;
    typedef flow::Vec<MODEL::size(),bool> JointDof;

    Data<bool> d_active;

    GeomagicViewer(Geomagic_driver * robot)
    : ros2::robot::RobotViewer<Geomagic_driver,GeomagicMeshes>(robot)
    , d_active(initData(&d_active, true, "active","Activate drawing")) {}

    void draw(Geomagic_driver * robot, const flow::gl::VisualParams * flag) override {
        if (d_active.getValue()) {

        glPushMatrix();

            flow::Mat<4,4, GLdouble> M;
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
        Vector3 P = robot->d_position.getValue().getCenter();
        Vector3 X = robot->d_position.getValue().getOrientation().rotate(Vector3(robot->d_scale.getValue()*10,0,0));
        Vector3 Y = robot->d_position.getValue().getOrientation().rotate(Vector3(0,robot->d_scale.getValue()*10,0));
        Vector3 Z = robot->d_position.getValue().getOrientation().rotate(Vector3(0,0,robot->d_scale.getValue()*10));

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
