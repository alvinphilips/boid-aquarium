#pragma once

#include <vector>

#include <Memory/Memory.h>
#include <Graphics/Renderer.h>
#include <Math/Bounds.h>
#include <Debug/AllocDebug.h>

#include "Boids/Fish.h"
#include "Boids/SpatialGrid.h"
#include "Player/Player.h"

namespace iris::app
{
    struct AppContext
    {
#if BUILD_PLATFORM_EMSCRIPTEN
        static constexpr size_t RendererReserve = memory::MEGABYTES(32);
        static constexpr size_t GlobalReserve = memory::MEGABYTES(16);
        static constexpr size_t MeshReserve = memory::KILOBYTES(32);
        static constexpr size_t FishReserve = memory::MEGABYTES(8);
#else
        static constexpr size_t RendererReserve = memory::MEGABYTES(128);
        static constexpr size_t GlobalReserve = memory::MEGABYTES(32);
        static constexpr size_t MeshReserve = memory::KILOBYTES(64);
        static constexpr size_t FishReserve = memory::MEGABYTES(16);
#endif

        graphics::Renderer renderer;
        player::Player player;
        std::vector<boids::BoidGroup> fish_groups = {};
        std::vector<graphics::InstancedDraw> instanced_draws = {};
        memory::ArenaAllocator global_alloc;
        memory::ArenaAllocator mesh_alloc;
        memory::ArenaAllocator fish_alloc;
        math::Bounds bounds;
        memory::Span<boids::Boid> all_fish = {};
        boids::SpatialGrid grid = {};
        const size_t fish_group_count;
        const size_t fish_per_group;
        const size_t total_fish;

        // Debug
        debug::AllocDebug global_alloc_debug;
        debug::AllocDebug mesh_alloc_debug;
        debug::AllocDebug fish_alloc_debug;
        debug::AllocDebug render_alloc_debug;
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
