#pragma once

#ifndef IRIS_GRAPHICS_VERTEX_H
#define IRIS_GRAPHICS_VERTEX_H

#include "Core/Math/Vectors.h"
#include "Core/Math/Color.h"

namespace iris::graphics::data
{
    using namespace core::math;

    /// Position and Color
    struct VertexPC
    {
        Vec4 position = Vec4::Zero();
        Color color = Color::White();
    };

    /// Position, Normal, Color
    struct VertexPNC
    {
        Vec4 position = Vec4::Zero();
        Vec4 normal = Vec3::Up().Expand<4>();
        Color color = Color::White();
    };
}

#endif
