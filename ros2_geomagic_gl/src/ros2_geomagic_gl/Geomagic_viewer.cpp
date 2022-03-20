#include <ros2_robot/RobotInterface.h>
#include <sofa/core/visual/VisualModel.h>
#include <ros2_robot_gl/RobotViewer.h>
#include <ros2_geomagic_gl/geomagic_meshes.h>
#include <ros2_geomagic/geomagic_model.h>
#include <sofa/core/visual/VisualFactory.h>
#include <ros2_geomagic_gl/Geomagic_viewer.h>
#include <ros2_geomagic/Geomagic_driver.h>

namespace ros2::geomagic {

int visual_Geomagic = sofa::core::visual::VisualFactory::RegisterClass()
.add<Geomagic_driver, GeomagicViewer >();

}
