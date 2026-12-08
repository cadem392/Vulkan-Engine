#pragma once

#include <cmath>

namespace vke::math {

    // --- Constants ---
    constexpr float PI = 3.14159265358979323846f;
    constexpr float TWO_PI = 2.0f * PI;
    constexpr float HALF_PI = 0.5f * PI;
    constexpr float EPSILON = 1e-6f;

    // --- Conversions ---
    constexpr float radians(float degrees) { return degrees * (PI / 180.0f); }
    constexpr float degrees(float radians) { return radians * (180.0f / PI); }

    // --- Utility Functions ---

    template <typename T> constexpr T min(T a, T b) { return (a < b) ? a : b; }
    template <typename T> constexpr T max(T a, T b) { return (a > b) ? a : b; }
    template <typename T> constexpr T clamp(T v, T lo, T hi) { return min(max(v, lo), hi); }

    constexpr float lerp(float a, float b, float t) { return a + t * (b - a); }
    constexpr float saturate(float v) { return clamp(v, 0.0f, 1.0f); }

    inline bool approximatelyEqual(float a, float b, float epsilon = EPSILON) {
        return std::fabs(a - b) <= epsilon;
    }

}