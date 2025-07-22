#include <assist/geomagic/Geomagic_viewer.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::geomagic {

int visual_Geomagic = assist::gl::VisualFactory::RegisterClass()
.add_gl<Geomagic_Driver, GeomagicViewer >();

}
