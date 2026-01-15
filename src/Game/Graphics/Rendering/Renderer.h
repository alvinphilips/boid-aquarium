#pragma once

#ifndef IRIS_GRAPHICS_RENDERING_RENDERER_H
#define IRIS_GRAPHICS_RENDERING_RENDERER_H

#include "Camera.h"
#include "Light.h"
#include "Core/Memory/Arena.h"

namespace iris::graphics::rendering
{
    struct RenderingContext
    {
        Camera camera;
        DirectionalLight mainLight;
        core::memory::ArenaAllocator allocator;

        RenderingContext(): allocator(core::memory::GIGABYTES(2)) {}
    };

    struct Shader
    {

    };

    struct Renderer
    {
        RenderingContext renderingContext;

        void SubmitMesh(data::Mesh& mesh, Shader& shader);
    };
}

#endif
