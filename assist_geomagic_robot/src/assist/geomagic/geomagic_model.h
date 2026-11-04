#pragma once

#include <math.h>
#include <assist/robot/RobotModel.h>
#include <assist/geomagic/TouchModel.h>

namespace assist::haptics::geomagic {

class GeomagicModel {
public:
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
      constexpr double MinValues[6] = {-180,-180,-180,-180,-180,-180};

      return MinValues[i];
    }

    static constexpr double getMaxValues(int i) {
      constexpr double MaxValues[6] = {180,180,180,180,180,180};

      return MaxValues[i];
    }

};

class GeomagicRobotModel : public robot::TRobotModel<GeomagicModel> {
public:
private:
};

// TouchModel as a data of the scene (link "model" of the kinematics nodes)
class TouchRobotModel : public TouchKinematics {
public:
    TouchRobotModel() : TouchKinematics(TouchModel) {}
};

}
