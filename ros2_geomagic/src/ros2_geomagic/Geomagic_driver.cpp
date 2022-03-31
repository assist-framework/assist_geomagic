#include <ros2_geomagic/Geomagic_driver.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::geomagic {

int Geomagic_driverClass = flow::RegisterObject("Geomagic_driver")
.add<Geomagic_driver>();

}
