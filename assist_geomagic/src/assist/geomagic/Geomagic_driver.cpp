#include <assist/geomagic/Geomagic_driver.h>
#include <assist/core/ObjectFactory.h>

namespace assist::geomagic {

int Geomagic_driverClass = assist::core::RegisterObject("Geomagic_driver")
.add_task<Geomagic_Driver>();

}
