#pragma once

#include <math.h>
#include <ros2_geomagic/mesh/mesh0.h>
#include <ros2_geomagic/mesh/mesh1.h>
#include <ros2_geomagic/mesh/mesh2.h>
#include <ros2_geomagic/mesh/mesh3.h>
#include <ros2_geomagic/mesh/mesh4.h>
#include <ros2_geomagic/mesh/mesh5.h>
#include <ros2_geomagic/mesh/mesh6.h>

namespace ros2 {

struct GeomagicModel {

    static constexpr unsigned size() { return 6; }

    static constexpr bool isModified() { return false; }

    static constexpr double getTheta(int i) {
      constexpr double Theta[6] = {0,0,0,M_PI/2,M_PI/2,M_PI/2};
      return Theta[i];
    }

    static constexpr double getAlpha(int i) {
      constexpr double Alpha[6] = {0,-M_PI/2,0,M_PI/2,-M_PI/2,M_PI/2};
      return Alpha[i];
    }

    static constexpr double getOffset(int i) {
      constexpr double Offset[6] = {0,0,13.3333,0,0,0};
      return Offset[i];
    }

    static constexpr double getLength(int i) {
      constexpr double Length[6] = {0,0,0,0,13.3333,0};
      return Length[i];
    }

    static constexpr double getMinValues(int i) {
      constexpr double MinValues[6] = {-180,-180,-180,-180,-180,-180};

      return MinValues[i];
    }

    static constexpr double getMaxValues(int i) {
      constexpr double MaxValues[6] = {180,180,180,180,180,180};

      return MaxValues[i];
    }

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
