# Each test file is its own small executable with a main() that returns
# non-zero on failure. CTest runs them all:
#   cmake --build build && ctest --test-dir build --output-on-failure
set(VKE_TESTS
    math/vec2_tests.cpp
    math/vec3_tests.cpp
    math/vec4_tests.cpp
    math/mat3_tests.cpp
    math/mat4_tests.cpp
    math/quat_tests.cpp
)

foreach(test_source ${VKE_TESTS})
    get_filename_component(test_name ${test_source} NAME_WE)   # e.g. vec3_tests
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} PRIVATE vke::engine)
    target_include_directories(${test_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    vke_enable_warnings(${test_name})
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
