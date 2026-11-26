#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/AssistForceFeedback.h>
#include <assist/sofaplugin/SofaFactory.h>

namespace assist::haptics::geomagic {


static const bool sofaObjectsRegistered = []() {
    sofa::core::ObjectRegistrationData assistFFBClass("AssistForceFeedback");
    assistFFBClass.add<AssistForceFeedback<sofa::defaulttype::Rigid3Types>>(true);

    sofa::core::ObjectFactory::getInstance()->registerObjects(assistFFBClass);
    return true;
}();


}
