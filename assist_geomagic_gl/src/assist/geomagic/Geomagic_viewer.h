#pragma once

#include <assist/gl/visual/VisualModel.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/gl/GLContext.h>
#include <assist/geomagic/Touch.h>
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

class GeomagicViewer : public gl::VisualModel<Touch> {
public:
    Params<Vec4f> d_ambient;
    Params<Vec4f> d_diffuse;
    Params<Vec4f> d_specular;
    Params<Vec4f> d_emissive;
    Params<float> d_shininess;

    GeomagicViewer(Touch * p)
    : gl::VisualModel<Touch>(p)
    , d_ambient(_init(Vec4f(0.1f,0.1f,0.1f,1.0f), "ambient","ambiant mtl"))
    , d_diffuse(_init(Vec4f(0.8f,0.8f,0.8f,1.0f), "diffuse","diffuse mtl"))
    , d_specular(_init(Vec4f(0.1f,0.1f,0.1f,1.0f), "specular","specular mtl"))
    , d_emissive(_init(Vec4f(0.1f,0.1f,0.1f,1.0f), "emissive","emissive mtl"))
    , d_shininess(_init(45.0f, "shininess","shininess mtl"))
    {}

    void draw(gl::VisualFlags * ) override {
        Touch * robot = getThis();
        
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

        glPushMatrix();

        core::Mat<4,4, GLdouble> M;

        robot->get_world_base_orientation().writeOpenGlMatrix((double*)M.ptr());
        Quat(0.521334, -0.477714, 0.477714, 0.521334).writeOpenGlMatrix((double*)M.ptr()); // the mesh is not upside up.
        M[3][0] = robot->p_base_position.getValue()[0] - 2.5;
        M[3][1] = robot->p_base_position.getValue()[1] + 2.7;
        M[3][2] = robot->p_base_position.getValue()[2] - 17.5;
         
        glScaled(robot->get_world_scale() * 10, robot->get_world_scale() * 10,robot->get_world_scale() * 10);
        glMultMatrixd((double*) M.ptr());
        

        computeNormals();

        for (unsigned i=0;i<GeomagicMeshes::size();i++) {
            drawPart(i);
            if(i < 3)
                GeomagicModel::getMatrix(M,i,robot->getJointAngle(i));
            else
                GeomagicModel::getMatrix(M,i,robot->getGimbleAngle(i));
            glMultTransposeMatrixd((double*) M.ptr());
        }

        glPopMatrix();

        auto const& e = robot->d_end_effector.getValue();
        auto const& pos = e.getCenter();
        auto const& dir = e.getOrientation();

        auto front = robot->p_scale.getValue() * dir.rotate(Vec3d(0, 0, -1));
        auto up = robot->p_scale.getValue() * dir.rotate(Vec3d(0, 1, 0));
        auto right = robot->p_scale.getValue() * dir.rotate(Vec3d(1, 0, 0));

        glDisable(GL_LIGHTING);
        glLineWidth(1);
        glBegin(GL_LINES);
            glColor3d(1,0,0);
            glVertex3d(pos[0],            pos[1],            pos[2]);
            glVertex3d(pos[0] + front[0], pos[1] + front[1], pos[2] + front[2]);
            glColor3d(0,1,0);
            glVertex3d(pos[0],            pos[1],            pos[2]);
            glVertex3d(pos[0] + up[0], pos[1] + up[1], pos[2] + up[2]);
            glColor3d(0,0,1);
            glVertex3d(pos[0],            pos[1],            pos[2]);
            glVertex3d(pos[0] + right[0], pos[1] + right[1], pos[2] + right[2]);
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
