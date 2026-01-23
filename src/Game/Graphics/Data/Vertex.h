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
}

#endif
