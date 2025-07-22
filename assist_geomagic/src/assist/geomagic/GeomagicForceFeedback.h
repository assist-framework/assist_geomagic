#pragma once

#include <math.h>
#include <iostream>

namespace assist::geomagic {

class GeomagicForceFeedback {
public:

    virtual void computeForce(double & fx,double & fy,double & fz) = 0;

    friend std::istream& operator >> ( std::istream& in, GeomagicForceFeedback & ) { return in; }

    friend std::ostream& operator << (std::ostream& out, const GeomagicForceFeedback & ) { return out; }
};

}
