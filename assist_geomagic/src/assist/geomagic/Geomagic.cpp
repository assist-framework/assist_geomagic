#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/Geomagic.h>

namespace assist::asyncneedle::deprecated {

static int GeomagicClass = core::ObjectFactory::RegisterObject()
.add<Geomagic>("Geomagic");

}
