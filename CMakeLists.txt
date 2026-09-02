cmake_minimum_required(VERSION 3.16)

project(CommonCentroidPlacement LANGUAGES CXX)

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(ABSL_PROPAGATE_CXX_STD ON)
set(ABSL_BUILD_TESTING OFF)
FetchContent_Declare(
    abseil
    URL https://github.com/abseil/abseil-cpp/archive/2065f4ded0558c6f89fee67c8e5228feb4eb960e.tar.gz
    URL_HASH SHA256=7f4240fe135c0b0dcdd2efa664f1393b1da7e25031e17560515f452182aa0c5e
)

FetchContent_Declare(
    rapidjson
    URL https://github.com/Tencent/rapidjson/archive/f54b0e47a08782a6131cc3d60f94d038fa6e0a51.tar.gz
    URL_HASH SHA256=4a76453d36770c9628d7d175a2e9baccbfbd2169ced44f0cb72e86c5f5f2f7cd
    SOURCE_SUBDIR unused
)

set(PUGIXML_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    pugixml
    URL https://github.com/zeux/pugixml/archive/c8033ce9d039e7f9d134877c363397b3cfe20816.tar.gz
    URL_HASH SHA256=4ae8941bc2c19e176c13153e5f53cefa8498aacab0063823b1efdebc719797d9
)

FetchContent_GetProperties(abseil)
if(NOT abseil_POPULATED)
    FetchContent_Populate(abseil)
    add_subdirectory(
        ${abseil_SOURCE_DIR}
        ${abseil_BINARY_DIR}
        EXCLUDE_FROM_ALL
    )
endif()

FetchContent_MakeAvailable(rapidjson)

FetchContent_GetProperties(pugixml)
if(NOT pugixml_POPULATED)
    FetchContent_Populate(pugixml)
    add_subdirectory(
        ${pugixml_SOURCE_DIR}
        ${pugixml_BINARY_DIR}
        EXCLUDE_FROM_ALL
    )
endif()

add_library(rapidjson_headers INTERFACE)
target_include_directories(
    rapidjson_headers
    SYSTEM INTERFACE ${rapidjson_SOURCE_DIR}/include
)

add_library(common_centroid_placement_core
    src/application.cc
    src/model.cc
    src/parsing.cc
    src/placement.cc
    src/serialization.cc
)

target_include_directories(common_centroid_placement_core PUBLIC include)
target_link_libraries(
    common_centroid_placement_core
    PUBLIC absl::status absl::statusor
    PRIVATE pugixml::pugixml rapidjson_headers
)

add_executable(common_centroid_placement src/main.cc)
target_link_libraries(
    common_centroid_placement
    PRIVATE common_centroid_placement_core
)

function(enable_strict_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(
            ${target}
            PRIVATE -Wall -Wextra -Werror
        )
    endif()
endfunction()

enable_strict_warnings(common_centroid_placement_core)
enable_strict_warnings(common_centroid_placement)
