#pragma once

#ifndef IRIS_GRAPHICS_RENDERING_CONTEXT_H
#define IRIS_GRAPHICS_RENDERING_CONTEXT_H

#include "Camera.h"
#include "Light.h"
#include "Core/IrisTime.h"
#include "Core/Memory/Memory.h"

namespace iris::graphics::rendering
{
    using namespace iris::core::memory;

    struct RenderingContext
    {
        Camera camera;
        DirectionalLight mainLight;
        ArenaAllocator allocator;
        Color background;

        explicit RenderingContext(const size_t reserve): allocator(reserve) {}
    };
}

#endif
