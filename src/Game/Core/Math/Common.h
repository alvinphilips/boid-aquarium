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

    /// unsigned byte to UNORM (0-1 float range)
    constexpr float byte_to_unorm(const uint8_t byte)
    {
        return static_cast<float>(byte) / 255.0f;
    }

    /// UNORM (0-1 float range) to unsigned byte
    constexpr uint8_t unorm_to_byte(const float unorm)
    {
        return static_cast<uint8_t>(unorm * 255.0f);
    }

}

#endif
