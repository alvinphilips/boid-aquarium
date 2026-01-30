#pragma once

#include "Camera.h"
#include "Math/Color.h"

namespace iris::graphics
{
    struct RenderingContext
    {
        Camera camera;
        memory::ArenaAllocator allocator;
        math::Color background;

        explicit RenderingContext(const size_t reserve): allocator(reserve) {}
    };
}
