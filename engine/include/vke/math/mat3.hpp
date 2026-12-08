#pragma once

#include <cmath>
#include "./common.hpp"
#include "./vec3.hpp"

namespace vke::math {

    // Column-major: cols[c] is column c, so m[c].y is row 1 of column c (same as GLSL).
    // Note: don't upload a Mat3 to the GPU directly. In std140/std430 each column
    // of a mat3 is padded to 16 bytes; convert to Mat4 (or pad it) first.
    struct Mat3 {
        Vec3 cols[3];

        // --- Construction ---
        constexpr Mat3() : cols{ {1, 0, 0}, {0, 1, 0}, {0, 0, 1} } {}
        constexpr Mat3(const Vec3& c0, const Vec3& c1, const Vec3& c2) : cols{c0, c1, c2} {}
        static constexpr Mat3 identity() { return Mat3(); }

        // --- Access ---
        constexpr Vec3& operator[](int c) { return cols[c]; }
        constexpr const Vec3& operator[](int c) const { return cols[c]; }
    };

    // --- Matrix * Vector ---
    // A weighted sum of the columns: x * col0 + y * col1 + z * col2.
    constexpr Vec3 operator*(const Mat3& m, const Vec3& v) {
        return m[0] * v.x + m[1] * v.y + m[2] * v.z;
    }

    // --- Matrix * Matrix ---
    // Apply a to each column of b. (a * b) * v == a * (b * v): b happens first.
    constexpr Mat3 operator*(const Mat3& a, const Mat3& b) {
        return { a * b[0], a * b[1], a * b[2] };
    }

    // --- Matrix * Scalar ---
    constexpr Mat3 operator*(const Mat3& m, float s) { return { m[0] * s, m[1] * s, m[2] * s }; }
    constexpr Mat3 operator*(float s, const Mat3& m) { return m * s; }

    // --- Transpose ---
    constexpr Mat3 transpose(const Mat3& m) {
        return {
            { m[0].x, m[1].x, m[2].x },
            { m[0].y, m[1].y, m[2].y },
            { m[0].z, m[1].z, m[2].z }
        };
    }

    // --- Determinant ---
    // The signed volume of the box spanned by the three columns.
    constexpr float determinant(const Mat3& m) {
        return dot(m[0], cross(m[1], m[2]));
    }

    // --- Inverse ---
    // The rows of the inverse are the cross products of column pairs, divided by the determinant.
    // Undefined if the determinant is 0 (e.g. a scale of 0 on some axis).
    constexpr Mat3 inverse(const Mat3& m) {
        Vec3 r0 = cross(m[1], m[2]);
        Vec3 r1 = cross(m[2], m[0]);
        Vec3 r2 = cross(m[0], m[1]);
        float invDet = 1.0f / dot(m[0], r0);
        return transpose(Mat3{ r0, r1, r2 }) * invDet;
    }

    inline bool approximatelyEqual(const Mat3& a, const Mat3& b, float epsilon = EPSILON) {
        return approximatelyEqual(a[0], b[0], epsilon) &&
               approximatelyEqual(a[1], b[1], epsilon) &&
               approximatelyEqual(a[2], b[2], epsilon);
    }

    // --- Builders ---
    constexpr Mat3 scale(const Vec3& s) {
        return { {s.x, 0, 0}, {0, s.y, 0}, {0, 0, s.z} };
    }

    // Rotation around an arbitrary axis (Rodrigues' formula). Counter-clockwise
    // when looking down the axis toward the origin (right-handed).
    inline Mat3 rotate(float angleRadians, const Vec3& axis) {
        Vec3 a = normalize(axis);
        float c = std::cos(angleRadians), s = std::sin(angleRadians), t = 1.0f - c;
        return {
            { t*a.x*a.x + c,     t*a.x*a.y + s*a.z, t*a.x*a.z - s*a.y },
            { t*a.x*a.y - s*a.z, t*a.y*a.y + c,     t*a.y*a.z + s*a.x },
            { t*a.x*a.z + s*a.y, t*a.y*a.z - s*a.x, t*a.z*a.z + c     },
        };
    }

}
