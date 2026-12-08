#include <cstdio>

#include "vke/math/math.hpp"

using namespace vke::math;

int main() {
    // A cube at (0, 0, -5), turned 45 degrees around Y, seen by a camera at (0, 2, 3).
    Mat4 model      = trs(Vec3{0, 0, -5}, angleAxis(radians(45), Vec3{0, 1, 0}), Vec3(1));
    Mat4 view       = lookAt(Vec3{0, 2, 3}, Vec3{0, 0, -5}, Vec3{0, 1, 0});
    Mat4 projection = perspective(radians(60), 16.0f / 9.0f, 0.1f, 100.0f);
    Mat4 mvp        = projection * view * model;

    // Where does the cube's corner (1, 1, 1) end up on screen?
    Vec4 clip = mvp * Vec4(Vec3{1, 1, 1}, 1.0f);
    Vec3 ndc  = clip.xyz() / clip.w;

    std::printf("corner in NDC: (%.3f, %.3f, %.3f)\n", ndc.x, ndc.y, ndc.z);
    std::printf("x, y in [-1, 1] = on screen, z in [0, 1] = between near and far planes\n");
    return 0;
}
