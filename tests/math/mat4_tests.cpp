#include "test_utils.hpp"
#include "vke/math/mat4.hpp"

using namespace vke::math;

// Must match GLSL's mat4 to be copied straight into GPU buffers.
static_assert(sizeof(Mat4) == 64);
static_assert(alignof(Mat4) == 16);
static_assert(transformPoint(translate(Vec3{1, 2, 3}), Vec3{}).y == 2.0f);
static_assert(transformDirection(translate(Vec3{1, 2, 3}), Vec3{0, 0, 1}).z == 1.0f);

// Model/view/projection -> normalized device coordinates (after the perspective divide).
static Vec3 toNdc(const Mat4& m, const Vec3& p) {
    Vec4 clip = m * Vec4(p, 1.0f);
    return clip.xyz() / clip.w;
}

int main() {
    const Vec3 Y{0, 1, 0};

    // Inverse & determinant
    Mat4 M = translate(Vec3{5, -2, 7}) * rotate4(1.1f, Vec3{-1, 0.5f, 2}) * scale4(Vec3{2, 0.5f, 3});
    CHECK(approximatelyEqual(M * inverse(M), Mat4(), 1e-5f));
    CHECK(approximatelyEqual(inverse(M) * M, Mat4(), 1e-5f));
    CHECK(approximatelyEqual(determinant(M), 3.0f, 1e-4f));
    CHECK(approximatelyEqual(transpose(transpose(M)), M));

    // Order: scale, then rotate, then translate
    Vec3 p{1, 1, 1};
    Vec3 expected = rotate(1.1f, Vec3{-1, 0.5f, 2}) * Vec3{2, 0.5f, 3} + Vec3{5, -2, 7};
    CHECK(approximatelyEqual(transformPoint(M, p), expected));

    // Directions ignore translation
    CHECK(approximatelyEqual(transformDirection(translate(Vec3{9, 9, 9}), Y), Y));

    // Normal matrix keeps normals perpendicular to the surface under non-uniform scale
    Mat4 S = scale4(Vec3{4, 1, 1});
    Vec3 tangent = transformDirection(S, Vec3{1, 1, 0});
    Vec3 normal  = normalMatrix(S) * Vec3{1, -1, 0};
    CHECK(approximatelyEqual(dot(tangent, normal), 0.0f));

    // lookAt: camera at origin looking down -Z
    Vec3 eye{3, 4, 5}, target{-1, 0, 2};
    Mat4 V = lookAt(eye, target, Y);
    CHECK(approximatelyEqual(transformPoint(V, eye), Vec3{}));
    CHECK(approximatelyEqual(transformPoint(V, target), Vec3{0, 0, -distance(eye, target)}, 1e-5f));
    CHECK(transformPoint(V, eye + Y).y > 0);

    // perspective: Vulkan depth [0, 1] and Y flipped
    Mat4 P = perspective(radians(90), 1.0f, 0.1f, 100.0f);
    CHECK(approximatelyEqual(toNdc(P, Vec3{0, 0, -0.1f}).z, 0.0f, 1e-5f));   // near plane -> 0
    CHECK(approximatelyEqual(toNdc(P, Vec3{0, 0, -100}).z, 1.0f, 1e-5f));    // far plane  -> 1
    CHECK(toNdc(P, Vec3{0, 1, -5}).y < 0);                                   // up -> top of screen
    CHECK(approximatelyEqual(toNdc(P, Vec3{5, 0, -5}).x, 1.0f));             // 45 degrees -> edge
    CHECK(approximatelyEqual(P * inverse(P), Mat4(), 1e-4f));

    // orthographic: box corners map to clip-space corners
    Mat4 O = orthographic(-10, 10, -5, 5, 0.1f, 50.0f);
    CHECK(approximatelyEqual(toNdc(O, Vec3{10, 5, -0.1f}), Vec3{1, -1, 0}, 1e-5f));
    CHECK(approximatelyEqual(toNdc(O, Vec3{-10, -5, -50}), Vec3{-1, 1, 1}, 1e-5f));

    return vke_test::summary();
}
