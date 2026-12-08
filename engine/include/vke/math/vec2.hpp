#pragma once

#include <cmath>
#include "./common.hpp"

namespace vke::math {

    struct Vec2 {
        float x;
        float y;

        // --- Construction ---
        constexpr Vec2() : x(0), y(0) {}
        constexpr explicit Vec2(float v) : x(v), y(v) {}
        constexpr Vec2(float x, float y) : x(x), y(y) {}

        // --- Access ---
        constexpr float& operator[](int i) { return i == 0 ? x : y; }
        constexpr float operator[](int i) const { return i == 0 ? x : y; }
    };

    // --- Arithmetic Operators ---
    constexpr Vec2 operator+(const Vec2& a, const Vec2& b) { return { a.x + b.x, a.y + b.y }; }
    constexpr Vec2 operator-(const Vec2& a, const Vec2& b) { return { a.x - b.x, a.y - b.y }; }
    constexpr Vec2 operator-(const Vec2& v) { return { -v.x, -v.y }; }
    constexpr Vec2 operator*(const Vec2& a, float s) { return { a.x * s, a.y * s }; }
    constexpr Vec2 operator*(float s, const Vec2& a) { return { a.x * s, a.y * s }; }
    constexpr Vec2 operator*(const Vec2& a, const Vec2& b) { return { a.x * b.x, a.y * b.y }; }
    constexpr Vec2 operator/(const Vec2& a, float s) { return { a.x / s, a.y / s }; }

    // --- Compound Operators ---
    constexpr Vec2& operator+=(Vec2& a, const Vec2& b) { a = a + b; return a; }
    constexpr Vec2& operator-=(Vec2& a, const Vec2& b) { a = a - b; return a; }
    constexpr Vec2& operator*=(Vec2& a, float s) { a = a * s; return a; }
    constexpr Vec2& operator/=(Vec2& a, float s) { a = a / s; return a; }

    // --- Vector Operations ---
    constexpr float dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }
    constexpr float lengthSquared(const Vec2& v) { return dot(v, v); }

    // 2D "cross product": the z component of cross((a, 0), (b, 0)).
    // Positive if b is counter-clockwise from a, negative if clockwise, 0 if parallel.
    constexpr float cross(const Vec2& a, const Vec2& b) { return a.x * b.y - a.y * b.x; }

    // Rotate 90 degrees counter-clockwise.
    constexpr Vec2 perpendicular(const Vec2& v) { return { -v.y, v.x }; }

    inline float length(const Vec2& v) { return std::sqrt(dot(v, v)); }

    inline Vec2 normalize(const Vec2& v) {
        float len = length(v);
        return len > 0 ? v / len : Vec2(0);
    }

    inline float distance(const Vec2& a, const Vec2& b) { return length(b - a); }

    inline bool approximatelyEqual(const Vec2& a, const Vec2& b, float epsilon = EPSILON) {
        return approximatelyEqual(a.x, b.x, epsilon) &&
               approximatelyEqual(a.y, b.y, epsilon);
    }

    // --- Interpolation & Helpers ---
    constexpr Vec2 lerp(const Vec2& a, const Vec2& b, float t) { return a + t * (b - a); }
    constexpr Vec2 min(const Vec2& a, const Vec2& b) { return { min(a.x, b.x), min(a.y, b.y) }; }
    constexpr Vec2 max(const Vec2& a, const Vec2& b) { return { max(a.x, b.x), max(a.y, b.y) }; }

    constexpr Vec2 clamp(const Vec2& v, const Vec2& lo, const Vec2& hi) {
        return { clamp(v.x, lo.x, hi.x), clamp(v.y, lo.y, hi.y) };
    }

    inline Vec2 abs(const Vec2& v) { return { std::fabs(v.x), std::fabs(v.y) }; }

}
