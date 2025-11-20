#include <assist/geomagic/GeomagicDriver.h>
#include <assist/core/ObjectFactory.h>

namespace assist::geomagic {

int Geomagic_driverClass = assist::core::RegisterObject()
.add_task<Geomagic_Driver>("Geomagic_driver");

}
