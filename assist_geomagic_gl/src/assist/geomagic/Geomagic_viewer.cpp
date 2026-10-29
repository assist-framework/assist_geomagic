#include <assist/geomagic/Geomagic_viewer.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::haptics::geomagic {

int visual_Geomagic = assist::gl::OpenglFactory::RegisterGL()
.add<GeomagicViewer>();

}
