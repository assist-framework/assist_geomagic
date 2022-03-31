#include <ros2_robot/RobotInterface.h>
#include <ros2/flow/gl/VisualModel.h>
#include <ros2_robot/RobotViewer.h>
#include <ros2_geomagic/geomagic_meshes.h>
#include <ros2_geomagic/geomagic_model.h>
#include <ros2/flow/gl/VisualFactory.h>
#include <ros2_geomagic/Geomagic_viewer.h>
#include <ros2_geomagic/Geomagic_driver.h>

namespace ros2::geomagic {

int visual_Geomagic = flow::gl::VisualFactory::RegisterClass()
.add<Geomagic_driver, GeomagicViewer >();

}
