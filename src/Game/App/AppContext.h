#pragma once

#ifndef IRIS_APP_CONTEXT_H
#define IRIS_APP_CONTEXT_H

#include <vector>

#include <Core/Memory/Memory.h>
#include <Graphics/Rendering/Renderer.h>

#include "Boids/Fish.h"
#include "Boids/SpatialGrid.h"
#include "Core/Debug/Utils.h"
#include "Core/Math/Bounds.h"
#include "Player/Player.h"

namespace iris::app
{
    using namespace iris::core::memory;
    using namespace iris::graphics::rendering;

    struct AppContext
    {
        static constexpr size_t RendererReserve = MEGABYTES(128);
        static constexpr size_t GlobalReserve = MEGABYTES(32);
        static constexpr size_t MeshReserve = KILOBYTES(64);
        static constexpr size_t FishReserve = MEGABYTES(16);

        Renderer renderer;
        player::Player player;
        std::vector<boids::BoidGroup> fish_groups = {};
        std::vector<InstancedDraw> instanced_draws = {};
        ArenaAllocator global_alloc;
        ArenaAllocator mesh_alloc;
        ArenaAllocator fish_alloc;
        Bounds bounds;
        Span<boids::Boid> all_fish = {};
        boids::SpatialGrid grid = {};
        const size_t fish_group_count;
        const size_t fish_per_group;
        const size_t total_fish;

        // Debug
        core::debug::AllocDebug global_alloc_debug;
        core::debug::AllocDebug mesh_alloc_debug;
        core::debug::AllocDebug fish_alloc_debug;
        core::debug::AllocDebug render_alloc_debug;
        bool debug = false;

        explicit AppContext(const size_t groups = 20, const size_t per_group = 500) :
            renderer(RendererReserve),
            global_alloc(GlobalReserve), mesh_alloc(MeshReserve),
            fish_alloc(FishReserve), bounds(10),
            fish_group_count(groups), fish_per_group(per_group),
            total_fish(fish_group_count * fish_per_group),
            global_alloc_debug(&global_alloc, "Global"),
            mesh_alloc_debug(&mesh_alloc, "Mesh"), fish_alloc_debug(&fish_alloc, "Fish"),
            render_alloc_debug(&renderer.ctx.allocator, "Renderer") {}
    };
}

#endif
