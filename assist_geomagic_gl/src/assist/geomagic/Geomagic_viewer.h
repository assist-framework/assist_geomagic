#pragma once

#include <assist/gl/visual/VisualModel.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/gl/GLContext.h>
#include <assist/geomagic/GeomagicDriver.h>
#include <assist/geomagic/geomagic_meshes.h>
#include <assist/core/type/Mat.h>

namespace assist::geomagic {

static core::Mat<4,4, GLdouble> getInitialTransform() {
    core::Mat<4,4, GLdouble> M;

    const core::Rigid transformOmni1(Vector3(0,0,0),Quat(Vector3(1,0,0),-M_PI/2));
    const core::Rigid transformOmni2(Vector3(0,0,2.3483),Quat(Vector3(0,0,1),-M_PI/2));
    const core::Rigid transformOmni3(Vector3(-16.8473,0,0),Quat(Vector3(1,0,0),M_PI));

    const Rigid T = transformOmni1*transformOmni2*transformOmni3;
    T.writeOpenGlMatrix((double*) M.ptr());

    return M;
}

//change the axis of the omni
static const core::Mat<4,4, GLdouble> initialTransform = getInitialTransform();

class GeomagicViewer : public gl::VisualModel<Geomagic_Driver> {
public:
    typedef typename Geomagic_Driver::MODEL MODEL;

    typedef Vec<MODEL::size(),double> Joint;
    typedef Vec<6,bool> TargetDof;
    typedef Vec<MODEL::size(),bool> JointDof;

    Params<Vec4f> d_ambient;
    Params<Vec4f> d_diffuse;
    Params<Vec4f> d_specular;
    Params<Vec4f> d_emissive;
    Params<float> d_shininess;

    GeomagicViewer(Geomagic_Driver * p,BaseVisualModel * parent)
    : gl::VisualModel<Geomagic_Driver>(p,parent)
    , d_ambient(initParams(&d_ambient,Vec4f(0.1f,0.1f,0.1f,1.0f), "ambient","ambiant mtl"))
    , d_diffuse(initParams(&d_diffuse,Vec4f(0.8f,0.8f,0.8f,1.0f), "diffuse","diffuse mtl"))
    , d_specular(initParams(&d_specular,Vec4f(0.1f,0.1f,0.1f,1.0f), "specular","specular mtl"))
    , d_emissive(initParams(&d_emissive,Vec4f(0.1f,0.1f,0.1f,1.0f), "emissive","emissive mtl"))
    , d_shininess(initParams(&d_shininess,45.0f, "shininess","shininess mtl")) {}

    void draw(const gl::DisplayFlag * ) override {
        Geomagic_Driver * robot = getThis();
        glPushMatrix();

        computeNormals();

        core::Mat<4,4, GLdouble> M;
        robot->d_positionBase.getValue().writeOpenGlMatrix((double*) M.ptr());
        glMultMatrixd((double*) M.ptr());

        //scale the omni
        glScaled(robot->d_scale.getValue(),robot->d_scale.getValue(),robot->d_scale.getValue());

        //change the initial frame of the omni
        glMultMatrixd((double*) initialTransform.ptr());

        glEnable(GL_LIGHTING);

        Vec4f ambient = d_ambient.getValue();
        Vec4f diffuse = d_diffuse.getValue();
        Vec4f specular = d_specular.getValue();
        Vec4f emissive = d_emissive.getValue();
        float shininess = d_shininess.getValue();

        glMaterialfv (GL_FRONT_AND_BACK, GL_AMBIENT, ambient.data());
        glMaterialfv (GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse.data());
        glMaterialfv (GL_FRONT_AND_BACK, GL_SPECULAR, specular.data());
        glMaterialfv (GL_FRONT_AND_BACK, GL_EMISSION, emissive.data());
        glMaterialf (GL_FRONT_AND_BACK, GL_SHININESS, shininess);

        for (unsigned i=0;i<GeomagicMeshes::size();i++) {
            drawPart(i);
            GeomagicModel::getMatrix(M,i,robot->d_joints.getValue()[i]);
            glMultTransposeMatrixd((double*) M.ptr());
        }
        drawPart(6);

        glPopMatrix();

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
    }

    void drawPart(unsigned i) {
        const double * positions = GeomagicMeshes::getMeshPositions(i);
        const unsigned * triangles = GeomagicMeshes::getMeshTriangles(i);
        const double * normals = (const double*) m_normals[i].data();

        glVertexPointer(3, GL_DOUBLE, 0, positions);
        glNormalPointer(GL_DOUBLE, 0, normals);
        glDrawElements(GL_TRIANGLES, GeomagicMeshes::getMeshTriangleSize(i), GL_UNSIGNED_INT, triangles);

    }

    void computeNormals() {
        m_normals.resize(GeomagicMeshes::size());
        for (unsigned i=0;i<GeomagicMeshes::size();i++) {
            const Vec3d * positions = (const Vec3d*) GeomagicMeshes::getMeshPositions(i);
            const Vec3u * triangles = (const Vec3u*) GeomagicMeshes::getMeshTriangles(i);
            std::vector<Vec3d> & normals = m_normals[i];

            normals.clear();
            normals.resize(GeomagicMeshes::getMeshPositionSize(i)/3);

            for (unsigned triangleID=0;triangleID<GeomagicMeshes::getMeshTriangleSize(i)/3;triangleID++) {
                auto triangle = triangles[triangleID];

                const Vec3d & v1 = positions[triangle[0]];
                const Vec3d & v2 = positions[triangle[1]];
                const Vec3d & v3 = positions[triangle[2]];

                Vec3d n = cross(v2 - v1, v3 - v1);
                n.normalize();

                normals[triangles[triangleID][0]] += n;
                normals[triangles[triangleID][1]] += n;
                normals[triangles[triangleID][2]] += n;
            }

            for (unsigned i=0;i<normals.size();i++) {
                normals[i].normalize();
            }
        }
    }

public:
    std::vector<std::vector<Vec3d> > m_normals;
};

}
