cmake_minimum_required(VERSION 3.16)

project(CommonCentroidPlacement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ccp_core
    src/application.cpp
    src/input_parser.cpp
    src/model.cpp
    src/placement.cpp
    src/serialization.cpp
)

target_include_directories(ccp_core PUBLIC include)

add_executable(common_centroid_placement src/main.cpp)
target_link_libraries(common_centroid_placement PRIVATE ccp_core)

