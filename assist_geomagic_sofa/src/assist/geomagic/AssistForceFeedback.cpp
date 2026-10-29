#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/AssistForceFeedback.h>
#include <assist/sofaplugin/SofaFactory.h>

namespace assist::haptics::geomagic {


static void register_sofa_objects(void) __attribute__((constructor));
static void register_sofa_objects(void)
{
    sofa::core::ObjectRegistrationData assistFFBClass("AssistForceFeedback");
    assistFFBClass.add<AssistForceFeedback<sofa::defaulttype::Rigid3Types>>(true);

    sofa::core::ObjectFactory::getInstance()->registerObjects(assistFFBClass);
}


}
