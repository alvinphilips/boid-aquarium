#pragma once

#include "Math/Vectors.h"
#include "Math/Color.h"

namespace iris::graphics
{
    /// Position and Color
    struct VertexPC
    {
        math::Vec4 position = math::Vec4::Zero();
        math::Color color = math::Color::White();
    };
}
