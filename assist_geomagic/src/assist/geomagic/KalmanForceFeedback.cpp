#include <assist/geomagic/KalmanForceFeedback.h>
#include <assist/core/ObjectFactory.h>

namespace assist::geomagic {

int KalmanForceFeedbackClass = assist::core::RegisterObject("KalmanForceFeedback")
.add_task<KalmanForceFeedback>()
.add_task<KalmanForceFeedback3D>();

}
