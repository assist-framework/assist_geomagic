#include <assist/core/ObjectFactory.h>
#include <assist/geomagic/Touch.h>

namespace assist::haptics::geomagic {

static int GeomagicClass = core::ObjectFactory::RegisterObject()
.add<Touch>(R"md(
Geomagic Touch (OpenHaptics). Measures, kinematic model and world are kept separate (the meshes only belong to the
3D view).

- **Measures**: buttons (`button1`, `button2`), pose of the TCP computed by the driver (centre of the gimbal), without
  any offset.
- **Model**: product of exponentials, identified on the device of the lab (identical to the pose of the driver), written
  in the class. `joints`: angles of the model (rad), theta = A q + b from the raw angles of the driver
  q = (j0 j1 j2 g0 g1 g2): signs of the gimbal, elbow of the parallelogram (theta_2 = j2 - j1), offsets. Frame of each
  body for the 3D view.
- **World** (cm): `end_effector` = `base_position` + `base_orientation` * (`scale` * TCP); the driver gives mm,
  converted to cm; `scale` is a pure amplification (1: real size).
- **Tip of the stylus**: block `ToolTip` (plugin assist_robot), pose = `end_effector`, offset = 0.444 0.014 -3.419 cm
  (`tool_orientation` = identity).

The device is opened when the scene is loaded, and again when `device_name` changes. It starts paused (`sync`, menu Haptic Control).
)md");


}
