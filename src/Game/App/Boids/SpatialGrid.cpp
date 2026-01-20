#include "SpatialGrid.h"

#include <algorithm>
#include <cstdint>

#include <App/AppContext.h>

namespace iris::app::boids
{
    void SpatialGrid::InitGridAlloc(ArenaAllocator& alloc, const Bounds& bounds, const float cell_size)
    {
        origin = bounds.min_point;
        this->cell_size = cell_size;

        const auto dimensions = Vector<uint32_t, 3>((bounds.max_point - origin)
            / cell_size) + Vector<uint32_t, 3>::One();

        width = dimensions.x;
        height = dimensions.y;
        depth = dimensions.z;

        const auto total_cells = width * height * depth;

        cell_start = alloc.PushArrayNonZero<uint32_t>(total_cells);
        cell_count = alloc.PushArrayNonZero<uint32_t>(total_cells);

        constexpr size_t MAX_BOIDS = 120000;
        indices = alloc.PushArray<uint32_t>(MAX_BOIDS);
    }

    void SpatialGrid::RebuildGrid(Span<BoidGroup> fish_groups)
    {
        const auto total_cells = width * height * depth;

        std::fill(cell_count.begin(), cell_count.end(), 0);

        uint32_t boid_index = 0;

        for (auto& group : fish_groups)
        {
            for (auto& fish : group.boids)
            {
                const auto cell = ComputeCellHash(fish.position);
                cell_count[cell]++;
                fish.id = boid_index++;
            }
        }

        uint32_t offset = 0;
        for (uint32_t i = 0; i < total_cells; i++)
        {
            cell_start[i] = offset;
            offset += cell_count[i];
            cell_count[i] = 0;
        }

        boid_index = 0;
        for (auto& group : fish_groups)
        {
            for (auto& fish : group.boids)
            {
                const auto cell = ComputeCellHash(fish.position);
                indices[cell_start[cell] + cell_count[cell]++] = boid_index++;
            }
        }
    }

    void InitSpatialGridAlloc(AppContext& app_ctx, const float cell_size = 1)
    {
    }
}
