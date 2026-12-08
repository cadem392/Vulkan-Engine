# A small app for trying out the engine while you build it.
add_executable(sandbox main.cpp)
target_link_libraries(sandbox PRIVATE vke::engine)
vke_enable_warnings(sandbox)
