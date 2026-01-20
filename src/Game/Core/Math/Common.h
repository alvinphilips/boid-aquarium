#pragma once

#ifndef IRIS_CORE_MATH_COMMON_H
#define IRIS_CORE_MATH_COMMON_H

#include <type_traits>
#include <cmath>

namespace iris::core::math
{
    template <typename T>
    inline constexpr T IRIS_PI = static_cast<T>(3.141592653589793238462643383279502884197);

    template <typename T>
    inline constexpr T IRIS_TAU = IRIS_PI<T> * static_cast<T>(2);

    template <typename T>
    inline constexpr T DEG_2_RAD = IRIS_PI<T> / static_cast<T>(180);

    template <typename T>
    inline constexpr T RAD_2_DEG = static_cast<T>(180) / IRIS_PI<T>;

    template <typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>>
    constexpr T Deg2Rad(const T degrees)
    {
        return degrees * DEG_2_RAD<T>;
    }

    template <typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>>
    constexpr T Rad2Deg(const T radians)
    {
        return radians * RAD_2_DEG<T>;
    }

    template <typename T>
    constexpr T Max(const T a, const T b)
    {
        return a < b ? b : a;
    }

    template <typename T, typename = std::enable_if_t<std::is_arithmetic_v<T>>>
    constexpr T Clamp(const T value, const T min, const T max)
    {
        return value < min ? min : value > max ? max : value;
    }

    template <typename T, typename = std::enable_if_t<std::is_floating_point_v<T>>>
    constexpr T Clamp01(const T value)
    {
        return value < static_cast<T>(0) ? static_cast<T>(0) : value > static_cast<T>(1) ? static_cast<T>(1) : value;
    }

    template <typename T, typename U = float, typename = std::enable_if_t<std::is_floating_point_v<U>>>
    constexpr T Lerp(const T a, const T b, const U t)
    {
        return a + (b - a) * t;
    }

    template <typename T, typename U = float, typename = std::enable_if_t<std::is_floating_point_v<U>>>
    constexpr T LerpClamped(const T a, const T b, const U t)
    {
        return Lerp(a, b, Clamp01(t));
    }

    /// unsigned byte [0, 255] to UNORM [0, 1]
    constexpr float Byte2Unorm(const uint8_t byte)
    {
        return static_cast<float>(byte) / 255.0f;
    }

    /// UNORM [0, 1] to unsigned byte [0, 255]
    constexpr uint8_t Unorm2Byte(const float unorm)
    {
        return static_cast<uint8_t>(Clamp01(unorm) * 255.0f);
    }

    /// UNORM [0, 1] to SNORM [-1, 1]
    constexpr float Unorm2Snorm(const float unorm)
    {
        return unorm * 2.0f - 1.0f;
    }

    /// SNORM [-1, 1] to UNORM [0, 1]
    constexpr float Snorm2Unorm(const float snorm)
    {
        return (snorm + 1.0f) / 2.0f;
    }
}

#endif
