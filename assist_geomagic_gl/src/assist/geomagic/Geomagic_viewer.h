#pragma once

#include <assist/gl/visual/VisualModel.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/gl/GLContext.h>
#include <assist/geomagic/Touch.h>
#include <assist/geomagic/geomagic_meshes.h>

#include <array>
#include <vector>

namespace assist::haptics::geomagic {

class GeomagicViewer : public gl::VisualModel<Touch> {
public:
    Params<Vec4f> d_ambient;
    Params<Vec4f> d_diffuse;
    Params<Vec4f> d_specular;
    Params<Vec4f> d_emissive;
    Params<float> d_shininess;
    Params<double> d_frameSize;

    GeomagicViewer(Touch * p)
    : gl::VisualModel<Touch>(p)
    , d_ambient(_init(Vec4f(0.1f,0.1f,0.1f,1.0f), "ambient","ambiant mtl"))
    , d_diffuse(_init(Vec4f(0.8f,0.8f,0.8f,1.0f), "diffuse","diffuse mtl"))
    , d_specular(_init(Vec4f(0.1f,0.1f,0.1f,1.0f), "specular","specular mtl"))
    , d_emissive(_init(Vec4f(0.1f,0.1f,0.1f,1.0f), "emissive","emissive mtl"))
    , d_shininess(_init(45.0f, "shininess","shininess mtl"))
    , d_frameSize(_init(3.0, "frame_size", "Length of the axes of the end effector (cm, 0 = hidden)"))
    {
        computeNormals();
    }

    // box of the drawn device (world), so that the view can be centred on it
    // TODO : Precompute BBox 
    void computeBBox(gl::BoundingBox & res) override {
        Touch * touch = getThis();
        
        for (unsigned b = 0; b < GeomagicMeshes::size(); b++) {
            const Rigid F = meshFrame(touch, b);
            const double * p = GeomagicMeshes::getMeshPositions(b);
            for (unsigned i = 0; i + 2 < GeomagicMeshes::getMeshPositionSize(b); i += 30)   // one vertex out of ten
                res.include(F.getCenter() + F.getOrientation().rotate(Vec3d(p[i], p[i + 1], p[i + 2]) * touch->p_scale.getValue()));
        }
    }

    void draw(gl::VisualFlags *) override {
        Touch * touch = getThis();

        glEnable(GL_LIGHTING);
        Vec4f ambient = d_ambient.getValue(), diffuse = d_diffuse.getValue(), specular = d_specular.getValue(),
              emissive = d_emissive.getValue();
        float shininess = d_shininess.getValue();
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient.data());
        glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse.data());
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular.data());
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissive.data());
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);

        // meshes (cm), amplified like the device by scale
        const double s = touch->p_scale.getValue();
        for (unsigned b = 0; b < GeomagicMeshes::size(); b++) {
            glPushMatrix();
            multiply(meshFrame(touch, b));
            glScaled(s, s, s);
            drawPart(b);
            glPopMatrix();
        }

        // end effector (x red, y green, z blue)
        const double size = d_frameSize.getValue();
        if (size > 0.0) {
            const Rigid e = touch->d_end_effector.getValue();
            const Vec3d c = e.getCenter();
            glDisable(GL_LIGHTING);
            glLineWidth(2);
            glBegin(GL_LINES);
            for (unsigned a = 0; a < 3; a++) {
                Vec3d axis(0, 0, 0);
                axis[a] = size;
                axis = e.getOrientation().rotate(axis);
                glColor3d(a == 0, a == 1, a == 2);
                glVertex3d(c[0], c[1], c[2]);
                glVertex3d(c[0] + axis[0], c[1] + axis[1], c[2] + axis[2]);
            }
            glEnd();
            glEnable(GL_LIGHTING);
        }
    }

private:
    std::vector<std::vector<Vec3d>> m_normals;

    // frame given in the frame of the driver (mm) -> world (cm): base_position + base_orientation * (world_scale * p)
    static Rigid worldFrame(Touch * touch, const Rigid & inDriver) {
        const Quat base = touch->get_world_base_orientation();
        return Rigid(touch->get_world_base_position() + base.rotate(touch->get_world_scale() * inDriver.getCenter()),
                     base * inDriver.getOrientation());
    }

    static void multiply(const Rigid & r) {
        core::Mat<4,4, GLdouble> M;
        r.getOrientation().writeOpenGlMatrix((double *) M.ptr());
        M[3][0] = r.getCenter()[0];
        M[3][1] = r.getCenter()[1];
        M[3][2] = r.getCenter()[2];
        glMultMatrixd((double *) M.ptr());
    }

    // the meshes are in the frames of the model at theta = 0 (cm, frame of the driver): each body carries its mesh
    Rigid meshFrame(Touch * touch, unsigned b) const {
        return worldFrame(touch, touch->get_model().body(b, touch->d_joints.getValue()));
    }

    void drawPart(unsigned i) {
        glVertexPointer(3, GL_DOUBLE, 0, GeomagicMeshes::getMeshPositions(i));
        glNormalPointer(GL_DOUBLE, 0, m_normals[i].data());
        glDrawElements(GL_TRIANGLES, GeomagicMeshes::getMeshTriangleSize(i), GL_UNSIGNED_INT, GeomagicMeshes::getMeshTriangles(i));
    }

    void computeNormals() {
        m_normals.resize(GeomagicMeshes::size());
        for (unsigned i = 0; i < GeomagicMeshes::size(); i++) {
            const Vec3d * positions = (const Vec3d *) GeomagicMeshes::getMeshPositions(i);
            const Vec3u * triangles = (const Vec3u *) GeomagicMeshes::getMeshTriangles(i);
            std::vector<Vec3d> & normals = m_normals[i];
            normals.assign(GeomagicMeshes::getMeshPositionSize(i) / 3, Vec3d(0, 0, 0));
            for (unsigned t = 0; t < GeomagicMeshes::getMeshTriangleSize(i) / 3; t++) {
                const auto & tri = triangles[t];
                Vec3d n = cross(positions[tri[1]] - positions[tri[0]], positions[tri[2]] - positions[tri[0]]);
                n.normalize();
                normals[tri[0]] += n;
                normals[tri[1]] += n;
                normals[tri[2]] += n;
            }
            for (auto & n : normals) n.normalize();
        }
    }
};

}
