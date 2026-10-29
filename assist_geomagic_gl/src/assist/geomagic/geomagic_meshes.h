#pragma once

#include <math.h>
#include <assist/geomagic/legacy/geomagic_model.h>
#include <assist/geomagic/mesh/mesh0.h>
#include <assist/geomagic/mesh/mesh1.h>
#include <assist/geomagic/mesh/mesh2.h>
#include <assist/geomagic/mesh/mesh3.h>
#include <assist/geomagic/mesh/mesh4.h>
#include <assist/geomagic/mesh/mesh5.h>
#include <assist/geomagic/mesh/mesh6.h>

namespace assist::haptics::geomagic {

struct GeomagicMeshes {

    static constexpr unsigned size() { return 7; }

    static constexpr const double * getMeshPositions(int i) {
        constexpr const double * positions[7] = { GeomagicModel_Mesh0::position,
                                                  GeomagicModel_Mesh1::position,
                                                  GeomagicModel_Mesh2::position,
                                                  GeomagicModel_Mesh3::position,
                                                  GeomagicModel_Mesh4::position,
                                                  GeomagicModel_Mesh5::position,
                                                  GeomagicModel_Mesh6::position };

        return positions[i];
    }

    static constexpr unsigned getMeshPositionSize(int i) {
        constexpr unsigned n_positions[7] = { sizeof(GeomagicModel_Mesh0::position)/sizeof(double),
                                              sizeof(GeomagicModel_Mesh1::position)/sizeof(double),
                                              sizeof(GeomagicModel_Mesh2::position)/sizeof(double),
                                              sizeof(GeomagicModel_Mesh3::position)/sizeof(double),
                                              sizeof(GeomagicModel_Mesh4::position)/sizeof(double),
                                              sizeof(GeomagicModel_Mesh5::position)/sizeof(double),
                                              sizeof(GeomagicModel_Mesh6::position)/sizeof(double) };

        return n_positions[i];
    }

    static constexpr const unsigned * getMeshTriangles(int i) {
        constexpr const unsigned * triangles[7] = { GeomagicModel_Mesh0::triangles,
                                                    GeomagicModel_Mesh1::triangles,
                                                    GeomagicModel_Mesh2::triangles,
                                                    GeomagicModel_Mesh3::triangles,
                                                    GeomagicModel_Mesh4::triangles,
                                                    GeomagicModel_Mesh5::triangles,
                                                    GeomagicModel_Mesh6::triangles };

        return triangles[i];
    }

    static constexpr unsigned getMeshTriangleSize(int i) {
        constexpr unsigned n_triangles[7] = { sizeof(GeomagicModel_Mesh0::triangles)/sizeof(unsigned),
                                              sizeof(GeomagicModel_Mesh1::triangles)/sizeof(unsigned),
                                              sizeof(GeomagicModel_Mesh2::triangles)/sizeof(unsigned),
                                              sizeof(GeomagicModel_Mesh3::triangles)/sizeof(unsigned),
                                              sizeof(GeomagicModel_Mesh4::triangles)/sizeof(unsigned),
                                              sizeof(GeomagicModel_Mesh5::triangles)/sizeof(unsigned),
                                              sizeof(GeomagicModel_Mesh6::triangles)/sizeof(unsigned) };

        return n_triangles[i];
    }

};

}
