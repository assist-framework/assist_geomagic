#include <assist/geomagic/KalmanForceFeedback.h>
#include <assist/core/ObjectFactory.h>

namespace assist::geomagic {

int KalmanForceFeedbackClass = assist::core::RegisterObject()
.add_task<KalmanForceFeedback>("KalmanForceFeedback")
.add_task<KalmanForceFeedback3D>("KalmanForceFeedback3D");

}
