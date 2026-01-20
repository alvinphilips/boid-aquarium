#pragma once

#ifndef IRIS_CORE_MATH_BOUNDS_H
#define IRIS_CORE_MATH_BOUNDS_H

#include "Vectors.h"

namespace iris::core::math
{
    struct Bounds
    {
        Vec3 min_point;
        Vec3 max_point;

        constexpr Bounds() : min_point(-0.5), max_point(0.5) {}
        explicit constexpr Bounds(const float half_size) : min_point(-half_size), max_point(half_size) {}

        [[nodiscard]] constexpr bool IsContained(const Vec3& point) const
        {
            return point.x > min_point.x && point.x < max_point.x
                && point.y > min_point.y && point.y < max_point.y
                && point.z > min_point.z && point.z < max_point.z;
        }

        [[nodiscard]] constexpr Vec3 Center() const
        {
            return (max_point + min_point) / 2;
        }
    };
}

#endif
