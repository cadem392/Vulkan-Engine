# The engine library.
#
# Right now the engine is header-only (just the math library), so it's an
# INTERFACE library: it has no .cpp files of its own and only passes its include
# path and C++ standard on to whatever links it.
#
# When you add the first .cpp (renderer, window, ...), switch to:
#   add_library(vke STATIC src/renderer/renderer.cpp ...)
# and change INTERFACE to PUBLIC below.
add_library(vke INTERFACE)
add_library(vke::engine ALIAS vke)

target_include_directories(vke INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(vke INTERFACE cxx_std_20)
