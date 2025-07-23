#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/AssistForceFeedback.h>
#include <assist/sofaplugin/SofaFactory.h>

namespace assist::geomagic {

int assistFFBClass = sofa::core::RegisterObject("AssistForceFeedback")
.add<AssistForceFeedback<sofa::defaulttype::Rigid3Types>>(true)
;

}
