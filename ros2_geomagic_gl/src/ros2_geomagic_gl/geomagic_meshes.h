#pragma once

#include <math.h>
#include <ros2_geomagic_gl/mesh/mesh0.h>
#include <ros2_geomagic_gl/mesh/mesh1.h>
#include <ros2_geomagic_gl/mesh/mesh2.h>
#include <ros2_geomagic_gl/mesh/mesh3.h>
#include <ros2_geomagic_gl/mesh/mesh4.h>
#include <ros2_geomagic_gl/mesh/mesh5.h>
#include <ros2_geomagic_gl/mesh/mesh6.h>

namespace ros2::geomagic {

struct GeomagicMeshes {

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
        constexpr unsigned n_positions[7] = { GeomagicModel_Mesh0::npositions,
                                              GeomagicModel_Mesh1::npositions,
                                              GeomagicModel_Mesh2::npositions,
                                              GeomagicModel_Mesh3::npositions,
                                              GeomagicModel_Mesh4::npositions,
                                              GeomagicModel_Mesh5::npositions,
                                              GeomagicModel_Mesh6::npositions };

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
        constexpr unsigned n_triangles[7] = { GeomagicModel_Mesh0::ntriangles,
                                              GeomagicModel_Mesh1::ntriangles,
                                              GeomagicModel_Mesh2::ntriangles,
                                              GeomagicModel_Mesh3::ntriangles,
                                              GeomagicModel_Mesh4::ntriangles,
                                              GeomagicModel_Mesh5::ntriangles,
                                              GeomagicModel_Mesh6::ntriangles };

        return n_triangles[i];
    }

};

}
