cmake_minimum_required(VERSION 3.16)
project(PNP CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB PNP_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM PNP_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)

find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)

add_library(pnp_core STATIC ${PNP_SOURCES})
target_include_directories(pnp_core PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(pnp_core PUBLIC SDL2::SDL2 SDL2_image::SDL2_image SDL2_ttf::SDL2_ttf)

add_executable(pnp src/main.cpp)
target_link_libraries(pnp pnp_core)
set_target_properties(pnp PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

enable_testing()
add_subdirectory(tests)
