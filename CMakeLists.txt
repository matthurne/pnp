cmake_minimum_required(VERSION 3.16)
project(PNP CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB PNP_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM PNP_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_library(pnp_core STATIC ${PNP_SOURCES})
target_include_directories(pnp_core PUBLIC ${CMAKE_SOURCE_DIR}/src)

add_executable(pnp src/main.cpp)
target_link_libraries(pnp pnp_core)

if(EMSCRIPTEN)
	# Web build: SDL2 and friends come from Emscripten ports; assets are
	# preloaded into the virtual filesystem at /data; output is index.html.
	set(PNP_EM_FLAGS -sUSE_SDL=2 -sUSE_SDL_IMAGE=2 -sUSE_SDL_TTF=2 "-sSDL2_IMAGE_FORMATS=[\"gif\",\"jpg\"]")
	target_compile_options(pnp_core PUBLIC ${PNP_EM_FLAGS})
	target_link_options(pnp PRIVATE ${PNP_EM_FLAGS}
		-sALLOW_MEMORY_GROWTH=1
		--preload-file ${CMAKE_SOURCE_DIR}/bin/data@/data
		--shell-file ${CMAKE_SOURCE_DIR}/web/shell.html)
	# Produces index.html (+ index.js, index.wasm, index.data) so a hosted copy opens at its root URL
	set_target_properties(pnp PROPERTIES SUFFIX ".html" OUTPUT_NAME "index")
	set_property(TARGET pnp APPEND PROPERTY LINK_DEPENDS ${CMAKE_SOURCE_DIR}/web/shell.html)
	# The shell page loads joystick.js from next to pnp.html
	configure_file(${CMAKE_SOURCE_DIR}/web/joystick.js ${CMAKE_BINARY_DIR}/joystick.js COPYONLY)
else()
	find_package(SDL2 REQUIRED)
	find_package(SDL2_image REQUIRED)
	find_package(SDL2_ttf REQUIRED)
	target_link_libraries(pnp_core PUBLIC SDL2::SDL2 SDL2_image::SDL2_image SDL2_ttf::SDL2_ttf)
	set_target_properties(pnp PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

	enable_testing()
	add_subdirectory(tests)
endif()
