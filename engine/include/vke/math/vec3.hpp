#pragma once

#include <cmath>
#include "./common.hpp"

namespace vke::math {

    struct Vec3 {
        float x;
        float y;
        float z;

        // --- Construction ---
        constexpr Vec3() : x(0), y(0), z(0) {}
        constexpr explicit Vec3(float v) : x(v), y(v), z(v) {}
        constexpr Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

        // --- Access ---
        constexpr float& operator[](int i) {
            return i == 0 ? x : (i == 1 ? y : z);
        }

        constexpr float operator[](int i) const {
            return i == 0 ? x : (i == 1 ? y : z);
        }
    };

    // --- Arithmetic Operators ---
        constexpr Vec3 operator+(const Vec3& a, const Vec3& b) {
            return { a.x + b.x, a.y + b.y, a.z + b.z };
        }

        constexpr Vec3 operator-(const Vec3& a, const Vec3& b) {
            return { a.x - b.x, a.y - b.y, a.z - b.z };
        }

        constexpr Vec3 operator-(const Vec3& v) {
            return { -v.x, -v.y, -v.z };
        }

        constexpr Vec3 operator*(const Vec3& a, float s) {
            return { a.x * s, a.y * s, a.z * s };
        }

        constexpr Vec3 operator*(float s, const Vec3& a) {
            return { a.x * s, a.y * s, a.z * s };
        }

        constexpr Vec3 operator*(const Vec3& a, const Vec3& b) {
            return { a.x * b.x, a.y * b.y, a.z * b.z };
        }

        constexpr Vec3 operator/(const Vec3& a, float s) {
            return { a.x / s, a.y / s, a.z / s };
        }

    // --- Compound Operators ---
        constexpr Vec3& operator+=(Vec3& a, const Vec3& b) {
            a = a + b;
            return a;
        }

        constexpr Vec3& operator-=(Vec3& a, const Vec3& b) {
            a = a - b;
            return a;
        }

        constexpr Vec3& operator*=(Vec3& a, float s) {
            a = a * s;
            return a;
        }

        constexpr Vec3& operator/=(Vec3& a, float s) {
            a = a / s;
            return a;
        }

    // --- Vector Operations ---
        constexpr float dot(const Vec3& a, const Vec3& b) {
            return a.x * b.x + a.y * b.y + a.z * b.z;
        }

        constexpr float lengthSquared(const Vec3& v) {
            return dot(v, v);
        }

        inline bool approximatelyEqual(const Vec3& a, const Vec3& b, float epsilon = EPSILON) {
            return approximatelyEqual(a.x, b.x, epsilon) &&
                   approximatelyEqual(a.y, b.y, epsilon) &&
                   approximatelyEqual(a.z, b.z, epsilon);
        }

        constexpr Vec3 cross(const Vec3& a, const Vec3& b) {
            return {
                a.y * b.z - a.z * b.y,
                a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x
            };
        }

        inline float length(const Vec3& v) {
            return std::sqrt(dot(v, v));
        }

        inline Vec3 normalize(const Vec3& v) {
            float len = length(v);
            return len > 0 ? v / len : Vec3(0);
        }

        inline float distance(const Vec3& a, const Vec3& b) {
            return length(b - a);
        }

        // --- Interpolation ---
        constexpr Vec3 lerp(const Vec3& a, const Vec3& b, float t) {
            return a + t * (b - a);
        }

        constexpr Vec3 min(const Vec3& a, const Vec3& b) {
            return { min(a.x, b.x), min(a.y, b.y), min(a.z, b.z) };
        }

        constexpr Vec3 max(const Vec3& a, const Vec3& b) {
            return { max(a.x, b.x), max(a.y, b.y), max(a.z, b.z) };
        }

        constexpr Vec3 clamp(const Vec3& v, const Vec3& lo, const Vec3& hi) {
            return { clamp(v.x, lo.x, hi.x), clamp(v.y, lo.y, hi.y), clamp(v.z, lo.z, hi.z) };
        }

        inline Vec3 abs(const Vec3& v) {
            return { std::fabs(v.x), std::fabs(v.y), std::fabs(v.z) };
        }

}