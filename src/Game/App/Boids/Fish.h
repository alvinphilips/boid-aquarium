#pragma once

#include "Core/Math/Matrix.h"
#include "Core/Math/Quaternion.h"
#include "Core/Math/Vectors.h"
#include "Core/Memory/Span.h"
#include "Graphics/Data/Vertex.h"

namespace iris::app::boids
{
    using namespace iris::core::math;
    using namespace iris::core::memory;
    using namespace iris::graphics::data;

    /// Not an enum class to improve bit manipulation readability
    namespace BoidFlags
    {
        inline constexpr uint16_t Cull = 1 << 0;
    };

    struct Boid // 48 bytes
    {
        Vec3 position;
        Quaternion rotation;
        // Velocity (separate floats for better packing)
        // Using a Vec3 here would switch us from 48 to 64 bytes
        // Due to Vec3 and Quaternion alignment, they should be aligned to a 16 byte address retaining perf benefit
        float vel_x = 0;
        float vel_y = 0;
        float vel_z = 0;
        uint16_t id = 0;
        uint16_t flags = 0; // BoidFlags (X X X X X X X X X X X X X X X Cull)
    };

    struct BoidGroup // 96 bytes
    {
        ReadOnlySpan<VertexPNC> vertices; // Mesh data
        Span<Boid> boids;
        Span<Mat4x4> transforms; // Cached transforms, generated from boid data
        float cohesion;
        float separation;
        float alignment;
        float light_affinity;
        float max_separation;
        float seek_range;
        float seek;
        float flee_range;
        float flee;
        float radius;
        float max_velocity;
        uint32_t count; // A 'slice' of boid transforms to draw
    };

}
