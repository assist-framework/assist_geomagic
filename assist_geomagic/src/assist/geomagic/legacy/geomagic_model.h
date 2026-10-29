#pragma once

#include <math.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::haptics::geomagic {

struct GeomagicModel {

    static constexpr unsigned size() { return 6; }

    static constexpr bool isModified() { return false; }

    static constexpr double getTheta(int i) {
      constexpr double Theta[6] = {0,0,0,M_PI/2,M_PI/2,M_PI/2};
      return Theta[i];
    }

    static constexpr double getAlpha(int i) {
      constexpr double Alpha[6] = {0,-M_PI/2,0,M_PI/2,-M_PI/2,M_PI/2};
      return Alpha[i];
    }

    static constexpr double getOffset(int i) {
      constexpr double Offset[6] = {0,0,13.3333,0,0,0};
      return Offset[i];
    }

    static constexpr double getLength(int i) {
      constexpr double Length[6] = {0,0,0,0,13.3333,0};
      return Length[i];
    }

    static constexpr double getMinValues(int i) {
      constexpr double MinValues[6] = {-M_PI/4,-M_PI/4,-M_PI/4,-M_PI/2,-M_PI/4,-M_PI/4};

      return MinValues[i];
    }

    static constexpr double getMaxValues(int i) {
      constexpr double MaxValues[6] = {M_PI/4,M_PI/4,M_PI/4,M_PI/2,M_PI/4,M_PI/4};

      return MaxValues[i];
    }

    static inline Rigid getInitialTransform() {
        auto changeOmniSpace = []() -> Rigid {
            const core::Rigid transformOmni1(Vector3(0,0,0),Quat(Vector3(1,0,0),-M_PI/2));
            const core::Rigid transformOmni2(Vector3(0,0,2.3483),Quat(Vector3(0,0,1),-M_PI/2));
            const core::Rigid transformOmni3(Vector3(-16.8473,0,0),Quat(Vector3(1,0,0),M_PI));

            return transformOmni1*transformOmni2*transformOmni3;
        };

        //change the initial frame of the omni
        static const Rigid initialTransform = changeOmniSpace();
        return initialTransform;
    }

    static void getMatrix(core::Mat<4,4, double> & M1, int index, double teta) {
        auto compute_dh_Matrix = [](double teta,double alpha, double a, double d) -> core::Mat<4,4, double> {
            core::Mat<4,4, double> M;

            const double dh_ct = cos(teta);
            const double dh_st = sin(teta);
            const double dh_ca = cos(alpha);
            const double dh_sa = sin(alpha);
            const double dh_a = a;
            const double dh_d = d;

            M[0][0] = dh_ct;
            M[0][1] = -dh_st*dh_ca;
            M[0][2] = dh_st*dh_sa;
            M[0][3] = dh_a*dh_ct;

            M[1][0] = dh_st;
            M[1][1] = dh_ct*dh_ca;
            M[1][2] = -dh_ct*dh_sa;
            M[1][3] = dh_a*dh_st;

            M[2][0] = 0;
            M[2][1] = dh_sa;
            M[2][2] = dh_ca;
            M[2][3] = dh_d;

            M[3][0] = 0;
            M[3][1] = 0;
            M[3][2] = 0;
            M[3][3] = 1;

            return M;
        };

        static core::Mat<4,4, double> dh_matrix[6] = { compute_dh_Matrix(getTheta(0),getAlpha(0),getOffset(0),getLength(0)),
                                                       compute_dh_Matrix(getTheta(1),getAlpha(1),getOffset(1),getLength(1)),
                                                       compute_dh_Matrix(getTheta(2),getAlpha(2),getOffset(2),getLength(2)),
                                                       compute_dh_Matrix(getTheta(3),getAlpha(3),getOffset(3),getLength(3)),
                                                       compute_dh_Matrix(getTheta(4),getAlpha(4),getOffset(4),getLength(4)),
                                                       compute_dh_Matrix(getTheta(5),getAlpha(5),getOffset(5),getLength(5)) };


        const double ct = cos(teta);
        const double st = sin(teta);

        const core::Mat<4,4, double> & M = dh_matrix[index];

        M1[0][0] =  M[0][0]*ct + M[0][1]*st;
        M1[0][1] = -M[0][0]*st + M[0][1]*ct;
        M1[0][2] =  M[0][2];
        M1[0][3] =  M[0][3];

        M1[1][0] =  M[1][0]*ct + M[1][1]*st;
        M1[1][1] = -M[1][0]*st + M[1][1]*ct;
        M1[1][2] =  M[1][2];
        M1[1][3] =  M[1][3];

        M1[2][0] =  M[2][0]*ct + M[2][1]*st;
        M1[2][1] = -M[2][0]*st + M[2][1]*ct;
        M1[2][2] =  M[2][2];
        M1[2][3] =  M[2][3];

        M1[3][0] =  M[3][0]*ct + M[3][1]*st;
        M1[3][1] = -M[3][0]*st + M[3][1]*ct;
        M1[3][2] =  M[3][2];
        M1[3][3] =  M[3][3];
    }

};

}
