#pragma once

#ifndef IRIS_APP_BOIDS_SPATIAL_GRID_H
#define IRIS_APP_BOIDS_SPATIAL_GRID_H

#include <Math/Vectors.h>
#include <Math/Common.h>
#include <Math/Bounds.h>
#include <Memory/Memory.h>

#include "Fish.h"

namespace iris::app
{
    struct AppContext;
}

namespace iris::app::boids
{
    struct SpatialGrid
    {
        math::Vec3 origin;
        uint32_t width;
        uint32_t height;
        uint32_t depth;
        float cell_size;
        memory::Span<uint32_t> indices;
        memory::Span<uint32_t> cell_start;
        memory::Span<uint32_t> cell_count;

        SpatialGrid(): width(1), height(1), depth(1), cell_size(1) {}

        void InitGridAlloc(AppContext* app_ctx, float cell_size = 1);

        [[nodiscard]] constexpr uint32_t ComputeCellHash(const math::Vec3& position) const
        {
            const auto relative = position - origin;

            const auto x = static_cast<uint32_t>(math::Clamp(relative.x / cell_size, 0.0f, static_cast<float>(width) - 1));
            const auto y = static_cast<uint32_t>(math::Clamp(relative.y / cell_size, 0.0f, static_cast<float>(height) - 1));
            const auto z = static_cast<uint32_t>(math::Clamp(relative.z / cell_size, 0.0f, static_cast<float>(depth) - 1));

            return x + y * width + z * width * height;
        }

        void RebuildGrid(memory::Span<Boid> all_fish);
    };
}

#endif
