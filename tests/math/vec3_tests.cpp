#include "test_utils.hpp"
#include "vke/math/vec3.hpp"

using namespace vke::math;

// Compile-time checks: these fail the build, not the test run.
static_assert(cross(Vec3{1, 0, 0}, Vec3{0, 1, 0}).z == 1.0f);   // right-handed
static_assert(lengthSquared(Vec3{1, 2, 2}) == 9.0f);

int main() {
    const Vec3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};
    const Vec3 a{1, 2, 3}, b{-4, 5, 0.5f};

    // Arithmetic
    CHECK(approximatelyEqual(a + b, Vec3{-3, 7, 3.5f}));
    CHECK(approximatelyEqual(a - b, Vec3{5, -3, 2.5f}));
    CHECK(approximatelyEqual(-a, Vec3{-1, -2, -3}));
    CHECK(approximatelyEqual(a * 2.0f, 2.0f * a));
    CHECK(approximatelyEqual(a * b, Vec3{-4, 10, 1.5f}));

    Vec3 c = a;
    c += b; c -= b; c *= 3.0f; c /= 3.0f;
    CHECK(approximatelyEqual(c, a));

    // Dot & cross
    CHECK(dot(X, Y) == 0);
    CHECK(approximatelyEqual(cross(X, Y), Z));
    CHECK(approximatelyEqual(cross(Y, Z), X));
    CHECK(approximatelyEqual(cross(Z, X), Y));
    CHECK(approximatelyEqual(cross(a, b), -cross(b, a)));
    CHECK(approximatelyEqual(dot(cross(a, b), a), 0.0f, 1e-4f));   // perpendicular to both
    CHECK(approximatelyEqual(dot(cross(a, b), b), 0.0f, 1e-4f));

    // Length & normalize
    CHECK(length(Vec3{3, 4, 0}) == 5.0f);
    CHECK(approximatelyEqual(length(normalize(b)), 1.0f));
    CHECK(approximatelyEqual(normalize(Vec3{}), Vec3{}));          // zero vector stays zero
    CHECK(approximatelyEqual(distance(Vec3{1, 1, 1}, Vec3{1, 4, 5}), 5.0f));

    // Interpolation & helpers
    CHECK(approximatelyEqual(lerp(a, b, 0), a));
    CHECK(approximatelyEqual(lerp(a, b, 1), b));
    CHECK(approximatelyEqual(clamp(Vec3{-5, 0.5f, 9}, Vec3(0), Vec3(1)), Vec3{0, 0.5f, 1}));
    CHECK(approximatelyEqual(min(a, b), Vec3{-4, 2, 0.5f}));
    CHECK(approximatelyEqual(max(a, b), Vec3{1, 5, 3}));
    CHECK(approximatelyEqual(abs(-a), a));

    return vke_test::summary();
}
