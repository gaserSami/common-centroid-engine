cmake_minimum_required(VERSION 3.24)
project(common_centroid_placement LANGUAGES CXX)

if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY
      "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)

FetchContent_Declare(
  CLI11
  GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
  GIT_TAG 37bb6edc5317e99af72ef48405e65d9ca5218861)

FetchContent_Declare(
  cpp_peglib
  GIT_REPOSITORY https://github.com/yhirose/cpp-peglib.git
  GIT_TAG 206fc7b2345d19c99b2bd2c8d443f1db2b3b2e00
  SOURCE_SUBDIR _header_only)

FetchContent_Declare(
  glaze
  GIT_REPOSITORY https://github.com/stephenberry/glaze.git
  GIT_TAG cadcadea26554cc4214769e358f981426e40a02a)

FetchContent_Declare(
  pugixml
  GIT_REPOSITORY https://github.com/zeux/pugixml.git
  GIT_TAG c8033ce9d039e7f9d134877c363397b3cfe20816)

FetchContent_MakeAvailable(CLI11 cpp_peglib glaze pugixml)
find_package(Threads REQUIRED)

add_library(cpp_peglib INTERFACE)
target_include_directories(cpp_peglib SYSTEM INTERFACE ${cpp_peglib_SOURCE_DIR})
target_link_libraries(cpp_peglib INTERFACE Threads::Threads)

add_library(ccp_core STATIC
  src/application/application.cc
  src/application/mapping.cc
  src/domain/placement.cc
  src/input/parsing.cc
  src/output/serialization.cc)

target_compile_features(ccp_core PUBLIC cxx_std_23)
target_include_directories(ccp_core PUBLIC include)
target_link_libraries(ccp_core PRIVATE cpp_peglib glaze::glaze pugixml::pugixml)
set_target_properties(ccp_core PROPERTIES CXX_EXTENSIONS OFF)

add_executable(common_centroid_placement src/main.cc)
target_link_libraries(common_centroid_placement PRIVATE ccp_core CLI11::CLI11)
set_target_properties(common_centroid_placement PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
  target_compile_options(ccp_core PRIVATE /W4 /permissive- /Zc:__cplusplus)
  target_compile_options(common_centroid_placement
                         PRIVATE /W4 /permissive- /Zc:__cplusplus)
else()
  target_compile_options(ccp_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion
                                          -Wsign-conversion)
  target_compile_options(common_centroid_placement
                         PRIVATE -Wall -Wextra -Wpedantic -Wconversion
                                 -Wsign-conversion)
endif()

include(CTest)

if(BUILD_TESTING)
  add_executable(self_check tests/self_check.cc)
  target_link_libraries(self_check PRIVATE ccp_core glaze::glaze)
  set_target_properties(self_check PROPERTIES CXX_EXTENSIONS OFF)
  if(MSVC)
    target_compile_options(self_check PRIVATE /W4 /permissive-
                                              /Zc:__cplusplus)
  else()
    target_compile_options(self_check PRIVATE -Wall -Wextra -Wpedantic
                                              -Wconversion -Wsign-conversion)
  endif()
  add_test(NAME self_check COMMAND self_check)
  add_test(NAME cell_limit COMMAND common_centroid_placement
           -i ${PROJECT_SOURCE_DIR}/samples/example-input.txt --max-cells 8)
  set_tests_properties(cell_limit PROPERTIES WILL_FAIL TRUE)
  add_test(NAME input_limit COMMAND common_centroid_placement
           -i ${PROJECT_SOURCE_DIR}/samples/example-input.txt --max-input-bytes 10)
  set_tests_properties(input_limit PROPERTIES WILL_FAIL TRUE)
  if(UNIX AND EXISTS "/dev/full")
    add_test(NAME output_failure COMMAND common_centroid_placement
             -i ${PROJECT_SOURCE_DIR}/samples/example-input.txt -o /dev/full)
    set_tests_properties(output_failure PROPERTIES WILL_FAIL TRUE)
  endif()
endif()
