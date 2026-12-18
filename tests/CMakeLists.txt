# Plain assert-based tests, run from bin/ so relative data/ paths resolve.
function(pnp_test name)
	add_executable(${name} ${name}.cpp)
	target_link_libraries(${name} pnp_core)
	add_test(NAME ${name} COMMAND ${name} WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
	set_tests_properties(${name} PROPERTIES ENVIRONMENT "SDL_VIDEODRIVER=dummy")
	# The tests rely on assert(); keep it enabled in every build type.
	target_compile_options(${name} PRIVATE -UNDEBUG)
endfunction()

pnp_test(test_collision)
pnp_test(test_smoke)
pnp_test(test_controls)
pnp_test(test_pointer)

# Joystick logic is plain JS; run it under node when available.
find_program(NODE_EXE node)
if(NODE_EXE)
	add_test(NAME test_joystick COMMAND ${NODE_EXE} ${CMAKE_SOURCE_DIR}/tests/test_joystick.js)
endif()
