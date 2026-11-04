#pragma once

#include <assist/robot/kinematics/IkSubproblems.h>
#include <assist/robot/models/ProductOfExponentials.h>

#include <array>
#include <cmath>
#include <tuple>

namespace assist::haptics::geomagic {

// Closed-form inverse: the last 3 axes cross at the tool point, so the position only depends on the first 3 joints
struct TouchKinematics : ProductOfExponentials<6> {
    using ProductOfExponentials<6>::ProductOfExponentials;

    // measured on one device (touch_limits.py), 0.05 rad of margin
    std::tuple<double,double> getJointLimit(int i) const override {
        static constexpr double low[6]  = {-1.00, -0.10, -2.45, -4.05, -1.45, -4.25};
        static constexpr double high[6] = { 1.10,  1.85, -0.30,  1.30,  1.20,  1.10};
        return {low[i], high[i]};
    }

    std::vector<std::string> ikMethods() const override { return {"analytic", "dls", "dls_free"}; }

    // q: the previous joints, then the solution inside the limits closest to them. false: no solution, q unchanged
    bool inverseModel(const Rigid & target, robot::RobotJoints & q) const override {
        using namespace robot::ik;
        std::array<double, 6> previous{};
        if ((unsigned) q.size() == 6) for (unsigned i = 0; i < 6; i++) previous[i] = q[i];

        const Vec3d tool = m_tool.getCenter();
        const Vec3d shoulder = m_joints[1].point;   // on the axes 0 and 1
        const Vec3d elbow = m_joints[2].point;
        const Vec3d a0 = m_joints[0].direction, a1 = m_joints[1].direction, a2 = m_joints[2].direction;
        const Vec3d a3 = m_joints[3].direction, a4 = m_joints[4].direction, a5 = m_joints[5].direction;

        bool found = false;
        double bestDistance = 0;
        std::array<double, 6> best{};
        const auto candidate = [&](const std::array<double, 6> & s) {
            std::array<double, 6> t = s;
            double distance = 0;
            for (unsigned i = 0; i < 6; i++) {
                t[i] += 2 * M_PI * std::round((previous[i] - t[i]) / (2 * M_PI));
                const auto [min, max] = getJointLimit(i);
                if (t[i] < min - LIMIT_TOLERANCE) t[i] += 2 * M_PI;
                else if (t[i] > max + LIMIT_TOLERANCE) t[i] -= 2 * M_PI;
                if (t[i] < min - LIMIT_TOLERANCE || t[i] > max + LIMIT_TOLERANCE) return;
                distance += (t[i] - previous[i]) * (t[i] - previous[i]);
            }
            if (!found || distance < bestDistance) { found = true; bestDistance = distance; best = t; }
        };

        const Vec3d toTarget = target.getCenter() - shoulder;
        // elbow: the distance from the shoulder to the target only depends on it
        for (const double t2 : atDistance(a2, elbow, tool, shoulder, toTarget.norm())) {
            const Quat R2 = rotation(a2, t2);
            const Vec3d moved = elbow + R2.rotate(tool - elbow) - shoulder;
            // shoulder and base: 2 crossing axes
            for (const auto & [t0, t1] : crossingAxes(a0, a1, moved, toTarget)) {
                const Quat arm = rotation(a0, t0) * rotation(a1, t1) * R2;
                // wrist: the rotation left for the joints 3, 4, 5
                Quat wrist = arm.inverse() * target.getOrientation() * m_tool.getOrientation().inverse();
                wrist.normalize();
                const Vec3d last = wrist.rotate(a5);
                const bool aligned = flat(a3, last).norm() < SINGULAR;   // joints 3 and 5 aligned: joint 3 stays
                auto solutions = crossingAxes(a3, a4, a5, last);
                if (solutions.empty()) solutions.push_back({previous[3], angle(a4, a5, last)});
                for (auto [t3, t4] : solutions) {
                    if (aligned) t3 = previous[3];
                    const Quat rest = (rotation(a3, t3) * rotation(a4, t4)).inverse() * wrist;
                    const Vec3d e = flat(a5, a4);
                    candidate({t0, t1, t2, t3, t4, angle(a5, e, rest.rotate(e))});
                }
            }
        }
        if (!found) return false;
        q = robot::RobotJoints(Eigen::VectorXd::Zero(6));
        for (unsigned i = 0; i < 6; i++) q[i] = best[i];
        return true;
    }

private:
    static constexpr double SINGULAR = 1e-6;
    static constexpr double LIMIT_TOLERANCE = 1e-6;
};

// Kinematic model of the Touch, identified on the device of the lab. No dependency on OpenHaptics.
inline constexpr TouchKinematics TouchModel = TouchKinematics({ 
        PoEBase::Joint{{-2.497909006e-09, -1, 3.109460099e-09}, {-6.408223689e-07, -5.234776381e-07, -168.3499997}},
        PoEBase::Joint{{-0.9996300477, 8.726720702e-10, 0.02719867218}, {-6.09569704e-07, 23.34999958, -168.3499993}},
        PoEBase::Joint{{-0.9996300477, -2.25771741e-09, 0.02719867211}, {3.626692026, 24.91651509, -35.05853125}},
        PoEBase::Joint{{0.02719864378, 0.001153344454, 0.9996293831}, {3.626692062, 24.91651563, -35.05853125}},
        PoEBase::Joint{{-0.003909239161, -0.9999915649, 0.001260132262}, {7.253631522, 25.07031471, 98.24204696}},
        PoEBase::Joint{{-0.9977928412, 0.003984173434, 0.066284029}, {7.253631545, 25.07031458, 98.24204731}},
    },  Rigid{{7.253631046, 25.07031458, 98.24204707}, {0.6832406697, -0.006339577309, -0.7301555606, 0.003859241136}},
    {1, 0, 0, 0, 0, 0,   0, 1, 0, 0, 0, 0,   0, -1, 1, 0, 0, 0,   0, 0, 0, -1, 0, 0,  0, 0, 0, 0, 1, 0,   0, 0, 0, 0, 0, -1},
    {0.027202021476003355, -0.011747673314039333, -1.5602020090030568, -1.5668542467379132, 0.03913542856032643, -1.5840972948206962}
);

} // namespace assist::haptics::geomagic
