#pragma once

#include <cmath>
#include "./common.hpp"
#include "./vec3.hpp"
#include "./mat3.hpp"
#include "./mat4.hpp"

namespace vke::math {

    // A rotation, stored as q = (x, y, z, w) = (sin(θ/2) * axis, cos(θ/2)).
    // Only unit-length quaternions are rotations, so normalize after building one
    // by hand or after many multiplications (float error makes them drift).
    struct Quat {
        float x;
        float y;
        float z;
        float w;

        // --- Construction ---
        constexpr Quat() : x(0), y(0), z(0), w(1) {}   // identity (no rotation)
        constexpr Quat(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
        static constexpr Quat identity() { return Quat(); }

        constexpr Vec3 xyz() const { return { x, y, z }; }
    };

    // --- Basic Operators ---
    constexpr Quat operator+(const Quat& a, const Quat& b) { return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
    constexpr Quat operator-(const Quat& a, const Quat& b) { return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
    constexpr Quat operator-(const Quat& q) { return { -q.x, -q.y, -q.z, -q.w }; }
    constexpr Quat operator*(const Quat& q, float s) { return { q.x * s, q.y * s, q.z * s, q.w * s }; }
    constexpr Quat operator*(float s, const Quat& q) { return q * s; }
    constexpr Quat operator/(const Quat& q, float s) { return { q.x / s, q.y / s, q.z / s, q.w / s }; }

    // --- Quaternion * Quaternion (Hamilton product) ---
    // Combines rotations: (a * b) rotates by b first, then by a. Same order as matrices.
    constexpr Quat operator*(const Quat& a, const Quat& b) {
        return {
            a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
            a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
            a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
            a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
        };
    }

    constexpr Quat& operator*=(Quat& a, const Quat& b) { a = a * b; return a; }

    // --- Quaternion * Vector (rotate a vector) ---
    // Optimized form of q * (v, 0) * conjugate(q).
    constexpr Vec3 operator*(const Quat& q, const Vec3& v) {
        Vec3 u = q.xyz();
        Vec3 t = 2.0f * cross(u, v);
        return v + q.w * t + cross(u, t);
    }

    // --- Core Operations ---
    constexpr float dot(const Quat& a, const Quat& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    }

    constexpr float lengthSquared(const Quat& q) { return dot(q, q); }

    inline float length(const Quat& q) { return std::sqrt(dot(q, q)); }

    inline Quat normalize(const Quat& q) {
        float len = length(q);
        return len > 0 ? q / len : Quat();
    }

    // Same axis, opposite angle. For a unit quaternion this IS the inverse rotation.
    constexpr Quat conjugate(const Quat& q) { return { -q.x, -q.y, -q.z, q.w }; }

    // Works for any non-zero quaternion. For unit ones, just use conjugate().
    constexpr Quat inverse(const Quat& q) { return conjugate(q) / lengthSquared(q); }

    // q and -q are the same rotation, so this checks both.
    inline bool approximatelyEqual(const Quat& a, const Quat& b, float epsilon = EPSILON) {
        auto same = [epsilon](const Quat& p, const Quat& q) {
            return approximatelyEqual(p.x, q.x, epsilon) && approximatelyEqual(p.y, q.y, epsilon) &&
                   approximatelyEqual(p.z, q.z, epsilon) && approximatelyEqual(p.w, q.w, epsilon);
        };
        return same(a, b) || same(a, -b);
    }

    // --- Builders ---

    // Rotation of angleRadians around axis (right-handed: counter-clockwise looking down the axis).
    inline Quat angleAxis(float angleRadians, const Vec3& axis) {
        Vec3 a = normalize(axis);
        float s = std::sin(angleRadians * 0.5f);
        return { a.x * s, a.y * s, a.z * s, std::cos(angleRadians * 0.5f) };
    }

    // Euler angles in radians: x = pitch, y = yaw, z = roll.
    // Applied roll first, then pitch, then yaw (q = yaw * pitch * roll), the usual
    // order for an FPS-style camera or character.
    inline Quat fromEuler(const Vec3& eulerRadians) {
        Quat pitch = angleAxis(eulerRadians.x, Vec3(1, 0, 0));
        Quat yaw   = angleAxis(eulerRadians.y, Vec3(0, 1, 0));
        Quat roll  = angleAxis(eulerRadians.z, Vec3(0, 0, 1));
        return yaw * pitch * roll;
    }

    // Shortest rotation that turns direction `from` into direction `to`.
    inline Quat fromTo(const Vec3& from, const Vec3& to) {
        Vec3 f = normalize(from);
        Vec3 t = normalize(to);
        float d = dot(f, t);

        if (d < -1.0f + EPSILON) {
            // Opposite directions: rotate 180 degrees around any perpendicular axis.
            Vec3 axis = cross(Vec3(1, 0, 0), f);
            if (lengthSquared(axis) < EPSILON) axis = cross(Vec3(0, 1, 0), f);
            return angleAxis(PI, axis);
        }

        Vec3 c = cross(f, t);
        return normalize(Quat{ c.x, c.y, c.z, 1.0f + d });
    }

    // --- Conversions ---

    constexpr Mat3 toMat3(const Quat& q) {
        float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
        float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
        float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;

        return {
            { 1 - 2 * (yy + zz), 2 * (xy + wz),     2 * (xz - wy)     },
            { 2 * (xy - wz),     1 - 2 * (xx + zz), 2 * (yz + wx)     },
            { 2 * (xz + wy),     2 * (yz - wx),     1 - 2 * (xx + yy) }
        };
    }

    constexpr Mat4 toMat4(const Quat& q) { return Mat4(toMat3(q)); }

    // Rotation matrix -> quaternion. The matrix must be a pure rotation (no scale).
    // Picks whichever of w, x, y, z is largest to divide by, which keeps it numerically stable.
    inline Quat fromMat3(const Mat3& m) {
        // R(row, col) = m[col].row
        float r00 = m[0].x, r11 = m[1].y, r22 = m[2].z;
        float r01 = m[1].x, r02 = m[2].x;
        float r10 = m[0].y, r12 = m[2].y;
        float r20 = m[0].z, r21 = m[1].z;

        float trace = r00 + r11 + r22;
        if (trace > 0) {
            float s = std::sqrt(trace + 1.0f) * 2.0f;
            return { (r21 - r12) / s, (r02 - r20) / s, (r10 - r01) / s, 0.25f * s };
        }
        if (r00 > r11 && r00 > r22) {
            float s = std::sqrt(1.0f + r00 - r11 - r22) * 2.0f;
            return { 0.25f * s, (r01 + r10) / s, (r02 + r20) / s, (r21 - r12) / s };
        }
        if (r11 > r22) {
            float s = std::sqrt(1.0f + r11 - r00 - r22) * 2.0f;
            return { (r01 + r10) / s, 0.25f * s, (r12 + r21) / s, (r02 - r20) / s };
        }
        float s = std::sqrt(1.0f + r22 - r00 - r11) * 2.0f;
        return { (r02 + r20) / s, (r12 + r21) / s, 0.25f * s, (r10 - r01) / s };
    }

    // --- Interpolation ---

    // Normalized lerp: fast, slightly uneven speed. Fine for small angles and blending.
    inline Quat nlerp(const Quat& a, Quat b, float t) {
        if (dot(a, b) < 0) b = -b;   // take the short way around
        return normalize(a + (b - a) * t);
    }

    // Spherical lerp: constant angular speed along the shortest arc.
    inline Quat slerp(const Quat& a, Quat b, float t) {
        float d = dot(a, b);
        if (d < 0) { b = -b; d = -d; }   // take the short way around

        if (d > 0.9995f) return nlerp(a, b, t);   // nearly identical: avoid dividing by ~0

        float theta = std::acos(d);
        float sinTheta = std::sin(theta);
        float wa = std::sin((1.0f - t) * theta) / sinTheta;
        float wb = std::sin(t * theta) / sinTheta;
        return a * wa + b * wb;
    }

    // --- Model matrix from translation, rotation, scale ---
    // Scale first, then rotate, then translate.
    inline Mat4 trs(const Vec3& translation, const Quat& rotation, const Vec3& scaling) {
        return translate(translation) * toMat4(rotation) * scale4(scaling);
    }

}
