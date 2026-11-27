#pragma once

#include <array>
#include <climits>
#include <assist/geomagic/legacy/force_feedback/GeomagicForceFeedback.h>
#include <assist/core/model/nodes/TaskNode.h>

namespace assist::haptics::geomagic {

using namespace std::chrono_literals;

class BaseKalmanFilter : public core::TaskNode {
public:

    class KalmanAccessor : public GeomagicForceFeedback {
    public:

        KalmanAccessor(BaseKalmanFilter * k)
        : m_kalman(k) {}

        void computeForce(const assist::Vec3d & pos_state, const assist::Quat & ori_state, Vec3d & f) const override {
            if (!m_kalman->d_force_feedback.isConnected()) {
                std::cerr << "No inpout forcefeedback is connected" << std::endl;
                return;
            }

            m_kalman->d_force_feedback.getValue().computeForce(pos_state,ori_state,f);

            if (m_kalman->d_activate.getValue())
                m_kalman->applyFilter(f);
        }

    private:
        BaseKalmanFilter * m_kalman;
    };

    DataLinkIn<GeomagicForceFeedback> d_force_feedback;
    DataOut<KalmanAccessor> d_filter_feedback;
    Params<bool> d_activate;

    BaseKalmanFilter()
    : d_force_feedback(_init("force_feedback", "Link to ForceFeedback"))
    , d_filter_feedback(_init(KalmanAccessor(this), "kalman_feedback","Link to ForceFeedback"))
    , d_activate(_init(true, "activated","Activate / deactivate the filter"))
    {}

    virtual void applyFilter(Vec3d & f) = 0;
};

class KalmanForceFeedback : public BaseKalmanFilter {
public:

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

    KalmanForceFeedback()
    : kfX(0.01, 0.1)
    , kfY(0.01, 0.1)
    , kfZ(0.01, 0.1)
    {}

    inline void applyFilter(Vec3d & f) override {
        f[0] = kfX.update(f[0]);
        f[1] = kfY.update(f[1]);
        f[2] = kfZ.update(f[2]);
    }


private:
    KalmanFilter kfX;
    KalmanFilter kfY;
    KalmanFilter kfZ;
};

class KalmanForceFeedback3D : public BaseKalmanFilter {
public:

    // --------------------------- //
    // Helpers pour matrices 3x3   //
    // --------------------------- //
    using Vec3 = std::array<double,3>;
    using Mat3 = std::array<std::array<double,3>,3>;

    static inline Mat3 mat3_identity() {
        Mat3 I;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) I[i][j] = (i==j) ? 1.0 : 0.0;
        return I;
    }

    static inline Mat3 mat3_add(const Mat3 &A, const Mat3 &B) {
        Mat3 C;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) C[i][j] = A[i][j] + B[i][j];
        return C;
    }

    static inline Mat3 mat3_sub(const Mat3 &A, const Mat3 &B) {
        Mat3 C;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) C[i][j] = A[i][j] - B[i][j];
        return C;
    }

    static inline Mat3 mat3_mul(const Mat3 &A, const Mat3 &B) {
        Mat3 C;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) {
                C[i][j] = 0.0;
                for (int k=0;k<3;k++) C[i][j] += A[i][k] * B[k][j];
            }
        return C;
    }

    static inline Vec3 mat3_vec_mul(const Mat3 &A, const Vec3 &v) {
        Vec3 r = {0.0,0.0,0.0};
        for (int i=0;i<3;i++) {
            r[i] = A[i][0]*v[0] + A[i][1]*v[1] + A[i][2]*v[2];
        }
        return r;
    }

    // inverse 3x3 with determinant check; returns identity if near-singular (with eps)
    static inline Mat3 mat3_inverse(const Mat3 &m, double eps = 1e-12) {
        // compute determinant
        double a = m[0][0], b = m[0][1], c = m[0][2];
        double d = m[1][0], e = m[1][1], f = m[1][2];
        double g = m[2][0], h = m[2][1], i = m[2][2];

        double det = a*(e*i - f*h) - b*(d*i - f*g) + c*(d*h - e*g);

        Mat3 inv = mat3_identity();
        if (std::fabs(det) < eps) {
            // near-singular: return identity scaled small (fallback)
            // Alternatively add eps to diagonal and compute inverse of (m + eps*I) externally.
            // Here we return pseudo-inverse-like fallback (identity) to avoid crash.
            return inv;
        }

        double invdet = 1.0 / det;

        inv[0][0] =  (e*i - f*h) * invdet;
        inv[0][1] = -(b*i - c*h) * invdet;
        inv[0][2] =  (b*f - c*e) * invdet;

        inv[1][0] = -(d*i - f*g) * invdet;
        inv[1][1] =  (a*i - c*g) * invdet;
        inv[1][2] = -(a*f - c*d) * invdet;

        inv[2][0] =  (d*h - e*g) * invdet;
        inv[2][1] = -(a*h - b*g) * invdet;
        inv[2][2] =  (a*e - b*d) * invdet;

        return inv;
    }

    static inline Mat3 mat3_transpose(const Mat3 &A) {
        Mat3 T;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) T[i][j] = A[j][i];
        return T;
    }

    // multiply a matrix by scalar
    static inline Mat3 mat3_scale(const Mat3 &A, double s) {
        Mat3 B;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) B[i][j] = A[i][j] * s;
        return B;
    }

    // multiply matrix and (I - K*H) where H=I -> (I - K)
    static inline Mat3 mat3_I_minus(const Mat3 &K) {
        Mat3 R;
        for (int i=0;i<3;i++) for (int j=0;j<3;j++) R[i][j] = ((i==j)?1.0:0.0) - K[i][j];
        return R;
    }

    // --------------------------- //
    // Kalman3D simple (A=I, H=I) //
    // --------------------------- //
    struct Kalman3D {
        Mat3 P; // estimation covariance
        Mat3 Q; // process covariance
        Mat3 R; // measurement covariance
        Vec3 x; // state (force estimate)
        bool enabled;

        Kalman3D() {
            P = mat3_identity();
            Q = mat3_scale(mat3_identity(), 0.01); // par défaut
            R = mat3_scale(mat3_identity(), 0.1);  // par défaut
            x = {0.0, 0.0, 0.0};
            enabled = true;
        }

        void setProcessCov(const Mat3 &Q_) { Q = Q_; }
        void setMeasureCov(const Mat3 &R_) { R = R_; }
        void setStateCov(const Mat3 &P_)   { P = P_; }
        void setState(const Vec3 &x0)      { x = x0; }
        void setEnabled(bool e) { enabled = e; }

        // z: measurement (force)
        Vec3 update(const Vec3 &z) {
            if (!enabled) return z;

            // Prediction (A=I): x_pred = x, P_pred = P + Q
            Vec3 x_pred = x;
            Mat3 P_pred = mat3_add(P, Q);

            // Innovation covariance S = P_pred + R (since H=I)
            Mat3 S = mat3_add(P_pred, R);

            // Inverse S
            Mat3 S_inv = mat3_inverse(S, 1e-14);

            // Kalman gain K = P_pred * S_inv
            Mat3 K = mat3_mul(P_pred, S_inv);

            // Innovation y = z - x_pred
            Vec3 y = { z[0] - x_pred[0], z[1] - x_pred[1], z[2] - x_pred[2] };

            // x = x_pred + K * y
            Vec3 Ky = mat3_vec_mul(K, y);
            x[0] = x_pred[0] + Ky[0];
            x[1] = x_pred[1] + Ky[1];
            x[2] = x_pred[2] + Ky[2];

            // P = (I - K) * P_pred
            Mat3 I_minus_K = mat3_I_minus(K);
            P = mat3_mul(I_minus_K, P_pred);

            return x;
        }
    };

    KalmanForceFeedback3D() {
        // Ajuste Q et R si nécessaire; exemples non-diagonaux :
        Mat3 Q = mat3_scale(mat3_identity(), 0.02); // plus adaptatif
        Mat3 R = mat3_scale(mat3_identity(), 0.05); // plus de confiance sur la mesure
        kf3d.setProcessCov(Q);
        kf3d.setMeasureCov(R);
        kf3d.setState({0.0,0.0,0.0});
        kf3d.setEnabled(true);
    }

    void applyFilter(Vec3d & f) override {
        Vec3 force({f[0],f[1],f[2]});
        Vec3 filtered = kf3d.update(force);

        f[0] = filtered[0];
        f[1] = filtered[1];
        f[2] = filtered[2];
    }


private:
    Kalman3D kf3d;

};

}
