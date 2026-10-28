#include <assist/geomagic/legacy/force_feedback/KalmanForceFeedback.h>
#include <assist/core/ObjectFactory.h>

namespace assist::geomagic {

int KalmanForceFeedbackClass = core::ObjectFactory::RegisterObject()
.add<KalmanForceFeedback>("KalmanForceFeedback")
.add<KalmanForceFeedback3D>("KalmanForceFeedback3D");

}
