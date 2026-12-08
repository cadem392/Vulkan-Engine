#include "test_utils.hpp"
#include "vke/math/quat.hpp"

using namespace vke::math;

static_assert((Quat() * Vec3{1, 2, 3}).x == 1.0f);   // identity at compile time

int main() {
    const Vec3 X{1, 0, 0}, Y{0, 1, 0}, Z{0, 0, 1};
    const Vec3 v{1.5f, -2, 0.7f};
    const Quat q  = angleAxis(radians(90), Y);
    const Quat q2 = normalize(Quat{0.3f, -0.5f, 0.2f, 0.8f});

    // Rotating vectors (right-handed, same as Mat3 rotate)
    CHECK(approximatelyEqual(q * X, -Z));
    CHECK(approximatelyEqual(toMat3(q2) * v, q2 * v));
    CHECK(approximatelyEqual(toMat3(angleAxis(1.3f, Vec3{1, 2, 3})), rotate(1.3f, Vec3{1, 2, 3})));

    // Combining: (a * b) applies b first
    CHECK(approximatelyEqual((q * q2) * v, q * (q2 * v)));

    // Inverse
    CHECK(approximatelyEqual(conjugate(q2) * (q2 * v), v));
    CHECK(approximatelyEqual(inverse(q2 * 3.0f) * (q2 * 3.0f), Quat()));

    // q and -q are the same rotation
    CHECK(approximatelyEqual(q, -q));

    // Matrix round trip, covering all 4 branches of fromMat3
    CHECK(approximatelyEqual(fromMat3(toMat3(q2)), q2));
    CHECK(approximatelyEqual(fromMat3(toMat3(angleAxis(PI, X))), angleAxis(PI, X)));
    CHECK(approximatelyEqual(fromMat3(toMat3(angleAxis(PI, Y))), angleAxis(PI, Y)));
    CHECK(approximatelyEqual(fromMat3(toMat3(angleAxis(PI, Z))), angleAxis(PI, Z)));
    CHECK(approximatelyEqual(fromMat3(toMat3(angleAxis(3.0f, Vec3{1, -1, 0.5f}))),
                             angleAxis(3.0f, Vec3{1, -1, 0.5f}), 1e-5f));

    // Interpolation
    Quat a = Quat(), b = angleAxis(radians(90), Y);
    CHECK(approximatelyEqual(slerp(a, b, 0), a));
    CHECK(approximatelyEqual(slerp(a, b, 1), b));
    CHECK(approximatelyEqual(slerp(a, b, 0.5f), angleAxis(radians(45), Y)));
    CHECK(approximatelyEqual(slerp(a, -b, 0.5f), angleAxis(radians(45), Y)));   // takes the short path
    CHECK(approximatelyEqual(nlerp(a, b, 0.5f), angleAxis(radians(45), Y)));

    // Builders
    CHECK(approximatelyEqual(fromTo(X, Y) * X, Y));
    CHECK(approximatelyEqual(fromTo(X, -X) * X, -X));                           // opposite directions
    CHECK(approximatelyEqual(fromTo(Y, -Y) * Y, -Y));
    CHECK(approximatelyEqual(fromEuler(Vec3{0, radians(90), 0}), q));
    Quat e = fromEuler(Vec3{0.3f, 1.2f, -0.4f});
    CHECK(approximatelyEqual(e, angleAxis(1.2f, Y) * angleAxis(0.3f, X) * angleAxis(-0.4f, Z)));
    CHECK(approximatelyEqual(length(e), 1.0f));

    // Model matrix
    CHECK(approximatelyEqual(trs(Vec3{1, 2, 3}, q, Vec3(2)),
                             translate(Vec3{1, 2, 3}) * rotate4(radians(90), Y) * scale4(Vec3(2))));

    return vke_test::summary();
}
