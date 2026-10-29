#pragma once

#include <math.h>
#include <iostream>
#include <assist/core/type/RigidTypes.h>

namespace assist::haptics::geomagic {

class GeomagicForceFeedback {
public:

    virtual void computeForce(const assist::Vec3d & pos_state, const assist::Quat & ori_state, Vec3d & f) const = 0;

    friend std::istream& operator >> ( std::istream& in, GeomagicForceFeedback & ) { return in; }

    friend std::ostream& operator << (std::ostream& out, const GeomagicForceFeedback & ) { return out; }
};

}
