#pragma once

// Umbrella header: include this to get the whole math library.
//   #include "vke/math/math.hpp"
//
// Dependency order: common -> vec2/vec3/vec4 -> mat3 -> mat4 -> quat

#include "./common.hpp"  // IWYU pragma: export
#include "./vec2.hpp"  // IWYU pragma: export
#include "./vec3.hpp"  // IWYU pragma: export
#include "./vec4.hpp"  // IWYU pragma: export
#include "./mat3.hpp"  // IWYU pragma: export
#include "./mat4.hpp"  // IWYU pragma: export
#include "./quat.hpp"  // IWYU pragma: export
