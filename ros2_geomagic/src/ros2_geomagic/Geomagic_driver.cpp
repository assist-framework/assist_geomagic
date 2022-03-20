#include <ros2_geomagic/Geomagic_driver.h>
#include <sofa/core/ObjectFactory.h>

namespace ros2::geomagic {

int Geomagic_driverClass = sofa::core::RegisterObject("Geomagic_driver")
.add<Geomagic_driver>();

}
