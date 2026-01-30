#pragma once

#include <Math/Matrix.h>
#include <Math/Vectors.h>
#include <Memory/Span.h>
#include "Graphics/Vertex.h"

namespace iris::app::boids
{
    /// Not an enum class to improve bit manipulation readability
    namespace BoidFlags
    {
        inline constexpr uint16_t Cull = 1 << 0;
    };

    struct Boid // 32 bytes
    {
        math::Vec3 position;
        // Velocity (separate floats for better packing)
        // Using a Vec3 here would switch us from 32 to 48 bytes
        // Due to Vec3 alignment (16), they should still be aligned to a 16 byte address retaining perf benefit
        float vel_x = 0;
        float vel_y = 0;
        float vel_z = 0;
        uint16_t id = 0;
        uint16_t flags = 0; // BoidFlags (X X X X X X X X X X X X X X X Cull)
    };

    struct BoidGroup // 104 bytes
    {
        memory::ReadOnlySpan<graphics::VertexPC> vertices; // Mesh data
        memory::Span<Boid> boids;
        memory::Span<math::Mat4x4> transforms; // Cached transforms, generated from boid data
        memory::Span<math::Vec3Int> grid_check_offsets;
        float cohesion;
        float separation;
        float alignment;
        float light_affinity;
        float max_separation;
        float flee_range;
        float flee;
        float radius;
        float max_velocity;
        uint32_t count; // A 'slice' of boid transforms to draw
    };

}
