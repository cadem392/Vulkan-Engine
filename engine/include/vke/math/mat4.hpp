#pragma once

#include <cmath>
#include "./common.hpp"
#include "./vec3.hpp"
#include "./vec4.hpp"
#include "./mat3.hpp"

// Conventions (used by every builder in this file):
//   - Column-major storage, column vectors: transformed = M * v. Same as GLSL.
//   - Right-handed world: +X right, +Y up, camera looks down -Z.
//   - Vulkan clip space: depth range [0, 1], and +Y points DOWN on screen.
//     perspective() and orthographic() flip Y for you, so the world stays +Y up.

namespace vke::math {

    // 64 bytes, 16-byte aligned: matches GLSL's mat4, so it can be memcpy'd into a
    // uniform buffer or push constant with no conversion.
    struct alignas(16) Mat4 {
        Vec4 cols[4];

        // --- Construction ---
        constexpr Mat4() : cols{ {1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1} } {}
        constexpr Mat4(const Vec4& c0, const Vec4& c1, const Vec4& c2, const Vec4& c3)
            : cols{c0, c1, c2, c3} {}

        // Puts a Mat3 (rotation/scale) in the upper-left, identity elsewhere.
        constexpr explicit Mat4(const Mat3& m)
            : cols{ {m[0], 0}, {m[1], 0}, {m[2], 0}, {0, 0, 0, 1} } {}

        static constexpr Mat4 identity() { return Mat4(); }

        // --- Access ---
        constexpr Vec4& operator[](int c) { return cols[c]; }
        constexpr const Vec4& operator[](int c) const { return cols[c]; }
    };

    static_assert(sizeof(Mat4) == 64, "Mat4 must be 64 bytes to match GLSL mat4");

    // --- Matrix * Vector ---
    constexpr Vec4 operator*(const Mat4& m, const Vec4& v) {
        return m[0] * v.x + m[1] * v.y + m[2] * v.z + m[3] * v.w;
    }

    // --- Matrix * Matrix ---
    // (a * b) * v == a * (b * v): b is applied first.
    // So a model matrix is translate * rotate * scale: scale first, translate last.
    constexpr Mat4 operator*(const Mat4& a, const Mat4& b) {
        return { a * b[0], a * b[1], a * b[2], a * b[3] };
    }

    // --- Matrix * Scalar ---
    constexpr Mat4 operator*(const Mat4& m, float s) {
        return { m[0] * s, m[1] * s, m[2] * s, m[3] * s };
    }

    constexpr Mat4 operator*(float s, const Mat4& m) { return m * s; }

    constexpr Mat4& operator*=(Mat4& a, const Mat4& b) { a = a * b; return a; }

    // --- Transform helpers ---
    // Point: w = 1, so translation applies.
    constexpr Vec3 transformPoint(const Mat4& m, const Vec3& p) {
        return (m * Vec4(p, 1.0f)).xyz();
    }

    // Direction: w = 0, so translation is ignored.
    constexpr Vec3 transformDirection(const Mat4& m, const Vec3& d) {
        return (m * Vec4(d, 0.0f)).xyz();
    }

    // --- Transpose ---
    constexpr Mat4 transpose(const Mat4& m) {
        return {
            { m[0].x, m[1].x, m[2].x, m[3].x },
            { m[0].y, m[1].y, m[2].y, m[3].y },
            { m[0].z, m[1].z, m[2].z, m[3].z },
            { m[0].w, m[1].w, m[2].w, m[3].w }
        };
    }

    // --- Upper-left 3x3 (rotation + scale, no translation) ---
    constexpr Mat3 toMat3(const Mat4& m) {
        return { m[0].xyz(), m[1].xyz(), m[2].xyz() };
    }

    // --- Determinant & Inverse ---
    // Built from the 2x2 sub-determinants of the top two rows (s0..s5) and the
    // bottom two rows (c0..c5). This is the Laplace expansion, with each 2x2
    // computed once and reused instead of recomputing 3x3 cofactors.
    constexpr float determinant(const Mat4& m) {
        float s0 = m[0][0] * m[1][1] - m[1][0] * m[0][1];
        float s1 = m[0][0] * m[1][2] - m[1][0] * m[0][2];
        float s2 = m[0][0] * m[1][3] - m[1][0] * m[0][3];
        float s3 = m[0][1] * m[1][2] - m[1][1] * m[0][2];
        float s4 = m[0][1] * m[1][3] - m[1][1] * m[0][3];
        float s5 = m[0][2] * m[1][3] - m[1][2] * m[0][3];

        float c5 = m[2][2] * m[3][3] - m[3][2] * m[2][3];
        float c4 = m[2][1] * m[3][3] - m[3][1] * m[2][3];
        float c3 = m[2][1] * m[3][2] - m[3][1] * m[2][2];
        float c2 = m[2][0] * m[3][3] - m[3][0] * m[2][3];
        float c1 = m[2][0] * m[3][2] - m[3][0] * m[2][2];
        float c0 = m[2][0] * m[3][1] - m[3][0] * m[2][1];

        return s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
    }

    // General inverse. Undefined if the determinant is 0.
    // For camera/model matrices that are only rotation + translation, a cheaper
    // option is: inverse = [transpose(R) | -transpose(R) * t].
    constexpr Mat4 inverse(const Mat4& m) {
        float s0 = m[0][0] * m[1][1] - m[1][0] * m[0][1];
        float s1 = m[0][0] * m[1][2] - m[1][0] * m[0][2];
        float s2 = m[0][0] * m[1][3] - m[1][0] * m[0][3];
        float s3 = m[0][1] * m[1][2] - m[1][1] * m[0][2];
        float s4 = m[0][1] * m[1][3] - m[1][1] * m[0][3];
        float s5 = m[0][2] * m[1][3] - m[1][2] * m[0][3];

        float c5 = m[2][2] * m[3][3] - m[3][2] * m[2][3];
        float c4 = m[2][1] * m[3][3] - m[3][1] * m[2][3];
        float c3 = m[2][1] * m[3][2] - m[3][1] * m[2][2];
        float c2 = m[2][0] * m[3][3] - m[3][0] * m[2][3];
        float c1 = m[2][0] * m[3][2] - m[3][0] * m[2][2];
        float c0 = m[2][0] * m[3][1] - m[3][0] * m[2][1];

        float invDet = 1.0f / (s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0);

        Mat4 r;
        r[0][0] = ( m[1][1] * c5 - m[1][2] * c4 + m[1][3] * c3) * invDet;
        r[0][1] = (-m[0][1] * c5 + m[0][2] * c4 - m[0][3] * c3) * invDet;
        r[0][2] = ( m[3][1] * s5 - m[3][2] * s4 + m[3][3] * s3) * invDet;
        r[0][3] = (-m[2][1] * s5 + m[2][2] * s4 - m[2][3] * s3) * invDet;

        r[1][0] = (-m[1][0] * c5 + m[1][2] * c2 - m[1][3] * c1) * invDet;
        r[1][1] = ( m[0][0] * c5 - m[0][2] * c2 + m[0][3] * c1) * invDet;
        r[1][2] = (-m[3][0] * s5 + m[3][2] * s2 - m[3][3] * s1) * invDet;
        r[1][3] = ( m[2][0] * s5 - m[2][2] * s2 + m[2][3] * s1) * invDet;

        r[2][0] = ( m[1][0] * c4 - m[1][1] * c2 + m[1][3] * c0) * invDet;
        r[2][1] = (-m[0][0] * c4 + m[0][1] * c2 - m[0][3] * c0) * invDet;
        r[2][2] = ( m[3][0] * s4 - m[3][1] * s2 + m[3][3] * s0) * invDet;
        r[2][3] = (-m[2][0] * s4 + m[2][1] * s2 - m[2][3] * s0) * invDet;

        r[3][0] = (-m[1][0] * c3 + m[1][1] * c1 - m[1][2] * c0) * invDet;
        r[3][1] = ( m[0][0] * c3 - m[0][1] * c1 + m[0][2] * c0) * invDet;
        r[3][2] = (-m[3][0] * s3 + m[3][1] * s1 - m[3][2] * s0) * invDet;
        r[3][3] = ( m[2][0] * s3 - m[2][1] * s1 + m[2][2] * s0) * invDet;
        return r;
    }

    // Matrix for transforming normals: transpose(inverse(upper-left 3x3)).
    // Needed when the model has non-uniform scale, otherwise normals get skewed.
    constexpr Mat3 normalMatrix(const Mat4& model) {
        return transpose(inverse(toMat3(model)));
    }

    inline bool approximatelyEqual(const Mat4& a, const Mat4& b, float epsilon = EPSILON) {
        return approximatelyEqual(a[0], b[0], epsilon) &&
               approximatelyEqual(a[1], b[1], epsilon) &&
               approximatelyEqual(a[2], b[2], epsilon) &&
               approximatelyEqual(a[3], b[3], epsilon);
    }

    // --- Model transform builders ---
    constexpr Mat4 translate(const Vec3& t) {
        Mat4 m;
        m[3] = Vec4(t, 1.0f);
        return m;
    }

    constexpr Mat4 scale4(const Vec3& s) { return Mat4(scale(s)); }

    inline Mat4 rotate4(float angleRadians, const Vec3& axis) {
        return Mat4(rotate(angleRadians, axis));
    }

    // --- Camera (view) matrix ---
    // Moves the world so the camera sits at the origin looking down -Z.
    inline Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
        Vec3 f = normalize(target - eye);    // forward
        Vec3 s = normalize(cross(f, up));    // right (side)
        Vec3 u = cross(s, f);                // true up

        return {
            { s.x, u.x, -f.x, 0 },
            { s.y, u.y, -f.y, 0 },
            { s.z, u.z, -f.z, 0 },
            { -dot(s, eye), -dot(u, eye), dot(f, eye), 1 }
        };
    }

    // --- Projection matrices (Vulkan: depth [0, 1], Y flipped) ---

    // fovY is the vertical field of view in radians. aspect = width / height.
    // Maps view-space z = -zNear to depth 0 and z = -zFar to depth 1.
    inline Mat4 perspective(float fovY, float aspect, float zNear, float zFar) {
        float f = 1.0f / std::tan(fovY * 0.5f);
        Mat4 m(Vec4(0), Vec4(0), Vec4(0), Vec4(0));
        m[0][0] = f / aspect;
        m[1][1] = -f;                                    // Vulkan Y flip
        m[2][2] = zFar / (zNear - zFar);
        m[2][3] = -1.0f;                                 // w_clip = -z_view (perspective divide)
        m[3][2] = (zNear * zFar) / (zNear - zFar);
        return m;
    }

    // Maps the box [left, right] x [bottom, top] x [-zNear, -zFar] to Vulkan clip space.
    constexpr Mat4 orthographic(float left, float right, float bottom, float top, float zNear, float zFar) {
        Mat4 m;
        m[0][0] = 2.0f / (right - left);
        m[1][1] = -2.0f / (top - bottom);                // Vulkan Y flip
        m[2][2] = -1.0f / (zFar - zNear);
        m[3][0] = -(right + left) / (right - left);
        m[3][1] = (top + bottom) / (top - bottom);       // Vulkan Y flip
        m[3][2] = -zNear / (zFar - zNear);
        return m;
    }

}
