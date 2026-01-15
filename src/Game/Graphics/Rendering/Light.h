#pragma once

#ifndef IRIS_GRAPHICS_LIGHT_H
#define IRIS_GRAPHICS_LIGHT_H

#include "Core/Math/Vectors.h"
#include "Core/Math/Color.h"

namespace iris::graphics::rendering
{
    using namespace core::math;

    struct DirectionalLight
    {
        Vec4 direction;
        Color color;

        constexpr DirectionalLight() : direction(Vec3::Down().Expand<4>(0)), color(Color::White()) {}
        explicit constexpr DirectionalLight(const Vec3& direction, const Color& color = Color::White())
            : direction(direction.Expand<4>(0)), color(color) {}
    };
}

#endif
