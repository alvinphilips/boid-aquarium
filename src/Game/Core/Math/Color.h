#pragma once

#ifndef IRIS_CORE_MATH_COLOR_H
#define IRIS_CORE_MATH_COLOR_H

#include "Common.h"

namespace iris::core::math
{
    /// RGBA Color, stored as four floats
    struct alignas(16) Color
    {
        float r; // Red
        float g; // Green
        float b; // Blue
        float a; // Alpha

        constexpr Color(): r(1.0f), g(1.0f), b(1.0f), a(1.0f) {}
        constexpr Color(const uint8_t r, const uint8_t g, const uint8_t b, const uint8_t a = 255)
            : r(byte_to_unorm(r)), g(byte_to_unorm(g)), b(byte_to_unorm(b)), a(byte_to_unorm(a)) {}

        // rgb field layout
        // | 00 - 07 | 08 - 15 | 16 - 23 | 24 - 31 | bits
        // |  blue   |  green  |   red   | unused  | component
        explicit constexpr Color(const uint32_t rgb, const uint8_t a = 255)
            : r(byte_to_unorm(rgb >> 16 & 0xFF)), g(byte_to_unorm(rgb >> 8 & 0xFF)), b(byte_to_unorm(rgb & 0xFF)),
            a(byte_to_unorm(a)) {}

        constexpr Color& operator *= (const float scalar) {
            r *= scalar;
            g *= scalar;
            b *= scalar;

            return *this;
        }

        constexpr Color operator * (const float scalar) const {
            auto result = *this;
            result *= scalar;
            return result;
        }

        static constexpr Color White() { return Color{255, 255, 255}; }
        static constexpr Color Black() { return Color{0, 0, 0}; }
        static constexpr Color Red() { return Color{255, 0, 0}; }
        static constexpr Color Green() { return Color{0, 255, 0}; }
        static constexpr Color Blue() { return Color{0, 0, 255}; }
        static constexpr Color Cyan() { return Color{0, 255, 255}; }
        static constexpr Color Magenta() { return Color{255, 0, 255}; }
    };

    static_assert(alignof(Color) == 16, "Color should be 16-byte aligned for SIMD.");
    static_assert(sizeof(Color) == 16, "Color should be 16 bytes.");
}

#endif
