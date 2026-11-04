#include <assist/core/ObjectFactory.h>
#include "geomagic_model.h"

namespace assist::haptics::geomagic {

static int RegisteredData = assist::core::ObjectFactory::RegisterData()
.add<GeomagicRobotModel>(R"(* The `GeomagicRobotModel` class represents the Geomagic Touch haptic interface.
     * It provides the Denavit-hartenberg parameters (`theta`, `alpha`, `offset`, `length`) for the 6 joints and their limits.
     )")
.add<TouchRobotModel>(R"(* The `TouchRobotModel` class is the kinematic model of the Geomagic Touch used by the `Touch` block
     * (product of exponentials, in mm), with its closed-form inverse and its joint limits.
     )");

}