#pragma once

#ifndef IRIS_APP_BOIDS_SPATIAL_GRID_H
#define IRIS_APP_BOIDS_SPATIAL_GRID_H

#include <Core/Math/Vectors.h>
#include <Core/Math/Common.h>
#include <Core/Memory/Span.h>

#include "Fish.h"
#include "Core/Math/Bounds.h"
#include "Core/Memory/Arena.h"

namespace iris::app
{
    struct AppContext;
}

namespace iris::app::boids
{
    using namespace iris::core::memory;
    using namespace iris::core::math;

    struct SpatialGrid
    {
        Vec3 origin;
        uint32_t width;
        uint32_t height;
        uint32_t depth;
        float cell_size;
        Span<uint32_t> indices;
        Span<uint32_t> cell_start;
        Span<uint32_t> cell_count;

        SpatialGrid(): width(1), height(1), depth(1), cell_size(1) {}

        void InitGridAlloc(ArenaAllocator& alloc, const Bounds& bounds, float cell_size = 1);

        [[nodiscard]] constexpr uint32_t ComputeCellHash(const Vec3& position) const
        {
            const auto relative = position - origin;

            const auto x = static_cast<uint32_t>(Clamp(relative.x / cell_size, 0.0f, static_cast<float>(width) - 1));
            const auto y = static_cast<uint32_t>(Clamp(relative.y / cell_size, 0.0f, static_cast<float>(height) - 1));
            const auto z = static_cast<uint32_t>(Clamp(relative.z / cell_size, 0.0f, static_cast<float>(depth) - 1));

            return x + y * width + z * width * height;
        }

        void RebuildGrid(Span<BoidGroup> fish_groups);
    };
}

#endif
