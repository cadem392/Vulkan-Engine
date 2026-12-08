#include "test_utils.hpp"
#include "vke/math/vec4.hpp"

using namespace vke::math;

// Must match GLSL's vec4 to be copied straight into GPU buffers.
static_assert(sizeof(Vec4) == 16);
static_assert(alignof(Vec4) == 16);

int main() {
    const Vec4 a{1, 2, 3, 4}, b{-1, 0.5f, 2, -3};

    // Construction from Vec3
    CHECK(approximatelyEqual(Vec4(Vec3{1, 2, 3}, 1), Vec4{1, 2, 3, 1}));
    CHECK(approximatelyEqual(Vec4(Vec3{1, 2, 3}, 0).xyz(), Vec3{1, 2, 3}));

    // Arithmetic
    CHECK(approximatelyEqual(a + b, Vec4{0, 2.5f, 5, 1}));
    CHECK(approximatelyEqual(a - b, Vec4{2, 1.5f, 1, 7}));
    CHECK(approximatelyEqual(a * 2.0f, 2.0f * a));

    Vec4 c = a;
    c += b; c -= b; c *= 3.0f; c /= 3.0f;
    CHECK(approximatelyEqual(c, a));

    // Dot, length, normalize
    CHECK(dot(a, b) == -1 + 1 + 6 - 12);
    CHECK(length(Vec4{1, 1, 1, 1}) == 2.0f);
    CHECK(approximatelyEqual(length(normalize(a)), 1.0f));
    CHECK(approximatelyEqual(normalize(Vec4{}), Vec4{}));

    // Helpers
    CHECK(approximatelyEqual(lerp(a, b, 1), b));
    CHECK(approximatelyEqual(abs(b), Vec4{1, 0.5f, 2, 3}));

    return vke_test::summary();
}
