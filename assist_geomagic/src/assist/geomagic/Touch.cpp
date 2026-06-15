#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/Touch.h>

namespace assist::geomagic {

static int GeomagicClass = core::ObjectFactory::RegisterObject()
.add<Touch>("Touch");

}
