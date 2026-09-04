cmake_minimum_required(VERSION 3.30)

project(common_centroid_placement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(absl CONFIG REQUIRED)
find_package(CLI11 CONFIG REQUIRED)
find_path(PEGLIB_INCLUDE_DIR NAMES peglib.h REQUIRED)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  if(CMAKE_CXX_COMPILER_VERSION VERSION_LESS 16.2)
    message(FATAL_ERROR "reflect-cpp C++26 reflection requires GCC 16.2+")
  endif()
  add_compile_options(-freflection)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-freflection-latest)
else()
  message(FATAL_ERROR
    "reflect-cpp C++26 reflection currently requires GCC 16.2+ or a Clang build with P2996 support")
endif()

include(FetchContent)

set(REFLECTCPP_USE_CPP26_REFLECTION ON CACHE BOOL "" FORCE)
set(REFLECTCPP_JSON ON CACHE BOOL "" FORCE)
set(REFLECTCPP_USE_BUNDLED_DEPENDENCIES ON CACHE BOOL "" FORCE)
set(REFLECTCPP_CSV ON CACHE BOOL "" FORCE)
set(REFLECTCPP_XML ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  reflectcpp
  GIT_REPOSITORY https://github.com/getml/reflect-cpp.git
  GIT_TAG main
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(reflectcpp)

add_executable(common_centroid_placement
  src/main.cc
  src/cli.cc

  src/application/application.cc
  src/application/problem_builder.cc

  src/input/parsing.cc

  src/domain/model.cc
  src/domain/placement.cc

  src/output/output_mapping.cc
  src/output/serialization.cc
  src/output/serialization_profiles.cc
)

target_include_directories(common_centroid_placement PRIVATE
  include
  ${PEGLIB_INCLUDE_DIR}
)

target_link_libraries(common_centroid_placement PRIVATE
  absl::status
  absl::statusor
  absl::strings
  CLI11::CLI11
  reflectcpp::reflectcpp
)

