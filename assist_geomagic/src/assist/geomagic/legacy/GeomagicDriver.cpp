#include <assist/geomagic/legacy/GeomagicDriver.h>
#include <assist/core/ObjectFactory.h>

namespace assist::geomagic {

int Geomagic_driverClass = assist::core::ObjectFactory::RegisterObject()
.add<Geomagic_Driver>("Geomagic_driver");

}
