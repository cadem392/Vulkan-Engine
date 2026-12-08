#include "test_utils.hpp"
#include "vke/math/vec2.hpp"

using namespace vke::math;

// Compile-time checks: these fail the build, not the test run.
static_assert(cross(Vec2{1, 0}, Vec2{0, 1}) == 1.0f);
static_assert(dot(Vec2{1, 0}, Vec2{0, 1}) == 0.0f);

int main() {
    const Vec2 X{1, 0}, Y{0, 1}, a{3, -2}, b{-1, 5};

    // Arithmetic
    CHECK(approximatelyEqual(a + b, Vec2{2, 3}));
    CHECK(approximatelyEqual(a - b, Vec2{4, -7}));
    CHECK(approximatelyEqual(a * 2.0f, 2.0f * a));
    CHECK(approximatelyEqual(a * b, Vec2{-3, -10}));

    Vec2 c = a;
    c += b; c -= b; c *= 4.0f; c /= 4.0f;
    CHECK(approximatelyEqual(c, a));

    // 2D cross: sign tells you which way you turn
    CHECK(cross(X, Y) > 0);            // Y is counter-clockwise from X
    CHECK(cross(Y, X) < 0);
    CHECK(cross(a, a * 3.0f) == 0);    // parallel
    CHECK(approximatelyEqual(perpendicular(X), Y));
    CHECK(dot(a, perpendicular(a)) == 0);

    // Length & normalize
    CHECK(length(Vec2{3, 4}) == 5.0f);
    CHECK(approximatelyEqual(length(normalize(a)), 1.0f));
    CHECK(approximatelyEqual(normalize(Vec2{}), Vec2{}));
    CHECK(approximatelyEqual(distance(Vec2{1, 1}, Vec2{4, 5}), 5.0f));

    // Helpers
    CHECK(approximatelyEqual(lerp(a, b, 0.5f), Vec2{1, 1.5f}));
    CHECK(approximatelyEqual(clamp(Vec2{-3, 9}, Vec2(0), Vec2(1)), Vec2{0, 1}));
    CHECK(approximatelyEqual(abs(Vec2{-2, 3}), Vec2{2, 3}));

    return vke_test::summary();
}
