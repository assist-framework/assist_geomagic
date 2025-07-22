cmake_minimum_required(VERSION 3.5)
project(assist_geomagic_sofa)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

find_package(assist_geomagic REQUIRED)
find_package(assist_sofa REQUIRED)
find_package(SofaSolvers REQUIRED)
find_package(Sofa.Component.Haptics REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME}
                            assist_geomagic
                            assist_sofa
                            SofaSolvers
                            Sofa.Component.Haptics)

assist_create_autoload(${PROJECT_NAME}
    assist_geomagic
    assist_sofa
    Sofa.Component.Haptics
)
