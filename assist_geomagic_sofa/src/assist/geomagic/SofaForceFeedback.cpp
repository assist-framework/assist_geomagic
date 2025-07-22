#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/SofaForceFeedback.h>
#include <assist/sofaplugin/SofaFactory.h>

namespace assist::geomagic {

int assistFFBClass = sofa::core::RegisterObject("AssistForceFeedback")
.add<AssistForceFeedback<sofa::defaulttype::Rigid3Types>>(true)
;

}
