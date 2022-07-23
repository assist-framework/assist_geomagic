 

add_subdirectory(ros2_geomagic)

if (NOT DEFINED BUILD_FLOW_GL OR ${BUILD_FLOW_GL})
    add_subdirectory(ros2_geomagic_gl)
endif()
