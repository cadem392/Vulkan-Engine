#include "test_utils.hpp"
#include "vke/math/mat3.hpp"

using namespace vke::math;

static_assert((Mat3() * Vec3{1, 2, 3}).z == 3.0f);   // identity at compile time

int main() {
    const Vec3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};

    // Identity & multiply
    const Vec3 v{1.5f, -2, 0.7f};
    CHECK(approximatelyEqual(Mat3() * v, v));
    CHECK(approximatelyEqual(scale(Vec3{2, 3, 4}) * Vec3(1), Vec3{2, 3, 4}));

    // Rotation (right-handed)
    CHECK(approximatelyEqual(rotate(radians(90), Y) * X, -Z));
    CHECK(approximatelyEqual(rotate(radians(90), Z) * X, Y));
    CHECK(approximatelyEqual(rotate(radians(90), X) * Y, Z));
    CHECK(approximatelyEqual(length(rotate(1.0f, Vec3{1, 2, 3}) * v), length(v)));   // keeps length

    // (A * B) * v == A * (B * v)
    Mat3 A = rotate(0.7f, Vec3{1, 2, 3}) * scale(Vec3{2, 3, 0.5f});
    Mat3 B = rotate(-1.2f, Vec3{0, 1, -1});
    CHECK(approximatelyEqual((A * B) * v, A * (B * v)));

    // Transpose, determinant, inverse
    CHECK(approximatelyEqual(transpose(transpose(A)), A));
    CHECK(approximatelyEqual(determinant(A), 3.0f, 1e-5f));    // det(rotation) = 1, det(scale) = 2*3*0.5
    CHECK(approximatelyEqual(A * inverse(A), Mat3()));
    CHECK(approximatelyEqual(inverse(A) * A, Mat3()));

    // A rotation's inverse is its transpose
    CHECK(approximatelyEqual(inverse(B), transpose(B)));

    return vke_test::summary();
}
