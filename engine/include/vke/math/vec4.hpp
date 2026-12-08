#pragma once

#include <cmath>
#include "./common.hpp"
#include "./vec3.hpp"

namespace vke::math {

    // 16-byte aligned so it matches GLSL's vec4 in uniform/storage buffers
    // and can be copied straight to the GPU.
    struct alignas(16) Vec4 {
        float x;
        float y;
        float z;
        float w;

        // --- Construction ---
        constexpr Vec4() : x(0), y(0), z(0), w(0) {}
        constexpr explicit Vec4(float v) : x(v), y(v), z(v), w(v) {}
        constexpr Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

        // Vec4(position, 1.0f) = a point (affected by translation)
        // Vec4(direction, 0.0f) = a direction (ignores translation)
        constexpr Vec4(const Vec3& v, float w) : x(v.x), y(v.y), z(v.z), w(w) {}

        // --- Access ---
        constexpr float& operator[](int i) {
            return i == 0 ? x : (i == 1 ? y : (i == 2 ? z : w));
        }

        constexpr float operator[](int i) const {
            return i == 0 ? x : (i == 1 ? y : (i == 2 ? z : w));
        }

        constexpr Vec3 xyz() const { return { x, y, z }; }
    };

    static_assert(sizeof(Vec4) == 16, "Vec4 must be 16 bytes to match GLSL vec4");

    // --- Arithmetic Operators ---
    constexpr Vec4 operator+(const Vec4& a, const Vec4& b) { return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
    constexpr Vec4 operator-(const Vec4& a, const Vec4& b) { return { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
    constexpr Vec4 operator-(const Vec4& v) { return { -v.x, -v.y, -v.z, -v.w }; }
    constexpr Vec4 operator*(const Vec4& a, float s) { return { a.x * s, a.y * s, a.z * s, a.w * s }; }
    constexpr Vec4 operator*(float s, const Vec4& a) { return { a.x * s, a.y * s, a.z * s, a.w * s }; }
    constexpr Vec4 operator*(const Vec4& a, const Vec4& b) { return { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }; }
    constexpr Vec4 operator/(const Vec4& a, float s) { return { a.x / s, a.y / s, a.z / s, a.w / s }; }

    // --- Compound Operators ---
    constexpr Vec4& operator+=(Vec4& a, const Vec4& b) { a = a + b; return a; }
    constexpr Vec4& operator-=(Vec4& a, const Vec4& b) { a = a - b; return a; }
    constexpr Vec4& operator*=(Vec4& a, float s) { a = a * s; return a; }
    constexpr Vec4& operator/=(Vec4& a, float s) { a = a / s; return a; }

    // --- Vector Operations ---
    constexpr float dot(const Vec4& a, const Vec4& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    }

    constexpr float lengthSquared(const Vec4& v) { return dot(v, v); }

    inline float length(const Vec4& v) { return std::sqrt(dot(v, v)); }

    inline Vec4 normalize(const Vec4& v) {
        float len = length(v);
        return len > 0 ? v / len : Vec4(0);
    }

    inline bool approximatelyEqual(const Vec4& a, const Vec4& b, float epsilon = EPSILON) {
        return approximatelyEqual(a.x, b.x, epsilon) &&
               approximatelyEqual(a.y, b.y, epsilon) &&
               approximatelyEqual(a.z, b.z, epsilon) &&
               approximatelyEqual(a.w, b.w, epsilon);
    }

    // --- Interpolation & Helpers ---
    constexpr Vec4 lerp(const Vec4& a, const Vec4& b, float t) { return a + t * (b - a); }

    constexpr Vec4 min(const Vec4& a, const Vec4& b) {
        return { min(a.x, b.x), min(a.y, b.y), min(a.z, b.z), min(a.w, b.w) };
    }

    constexpr Vec4 max(const Vec4& a, const Vec4& b) {
        return { max(a.x, b.x), max(a.y, b.y), max(a.z, b.z), max(a.w, b.w) };
    }

    constexpr Vec4 clamp(const Vec4& v, const Vec4& lo, const Vec4& hi) {
        return { clamp(v.x, lo.x, hi.x), clamp(v.y, lo.y, hi.y),
                 clamp(v.z, lo.z, hi.z), clamp(v.w, lo.w, hi.w) };
    }

    inline Vec4 abs(const Vec4& v) {
        return { std::fabs(v.x), std::fabs(v.y), std::fabs(v.z), std::fabs(v.w) };
    }

}
