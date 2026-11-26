cmake_minimum_required(VERSION 3.10)
project(assist_geomagic)

set(CMAKE_CXX_STANDARD 20)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

if(WIN32 AND NOT TARGET HD)
    set(_assist_openhaptics_roots "$ENV{3DTOUCH_BASE}" "C:/OpenHaptics/Developer/3.5.0")
    find_path(ASSIST_OPENHAPTICS_INCLUDE_DIR NAMES HD/hd.h
        HINTS ${_assist_openhaptics_roots} PATH_SUFFIXES include)
    find_library(ASSIST_OPENHAPTICS_HD_LIBRARY NAMES HD
        HINTS ${_assist_openhaptics_roots} PATH_SUFFIXES lib/x64/Release lib/x64)
    if(ASSIST_OPENHAPTICS_INCLUDE_DIR AND ASSIST_OPENHAPTICS_HD_LIBRARY)
        add_library(HD UNKNOWN IMPORTED GLOBAL)
        set_target_properties(HD PROPERTIES
            IMPORTED_LOCATION "${ASSIST_OPENHAPTICS_HD_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${ASSIST_OPENHAPTICS_INCLUDE_DIR}")
        assist_mark_target_external(HD)
    endif()
endif()

find_package(assist_core assist_haptics assist_robot REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} HD assist_core assist_haptics assist_robot )

assist_create_plugin(${PROJECT_NAME})
