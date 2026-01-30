#pragma once

#include "RenderingContext.h"
#include "Core/IrisTime.h"
#include "Memory/Memory.h"
#include "Graphics/Vertex.h"

namespace iris::graphics
{
    using InputVertices = memory::ReadOnlySpan<VertexPC>;
    using OutputVertices = memory::Span<VertexPC>;

    using VertexShader = OutputVertices(*)(RenderingContext& context, InputVertices input, const math::Mat4x4& transform);

    /// Simple fog based on the final z position [-1, 1]
    constexpr float SimpleFog(const math::Vec4& final_position)
    {
        const auto x = math::Clamp01(final_position.z / final_position.w);
        return x * x * x * x;
    }

    constexpr float BackgroundFog(const math::Vec4& final_position)
    {
        const auto x = math::Clamp01(final_position.z / final_position.w);
        return x * x;
    }

    inline OutputVertices DefaultUnlit(RenderingContext& ctx, const InputVertices input, const math::Mat4x4& transform = math::Mat4x4::Identity())
    {
        const auto mvp = ctx.camera.view_projection * transform;;
        auto out = ctx.allocator.PushArrayNonZero<VertexPC>(input.Size());
        for (size_t i = 0; i < input.Size(); i++)
        {
            out[i].position = Camera::TransformPosition(mvp, input[i].position);
            out[i].color = input[i].color;
        }
        return out;
    }

    inline OutputVertices SeaweedShader(RenderingContext& ctx, const InputVertices input, const math::Mat4x4& transform = math::Mat4x4::Identity())
    {
        const auto mvp = ctx.camera.view_projection * transform;;
        auto out = ctx.allocator.PushArrayNonZero<VertexPC>(input.Size());
        for (size_t i = 0; i < input.Size(); i++)
        {
            out[i].position = Camera::TransformPosition(mvp, input[i].position) + (math::Vec3::Right().Expand() * std::sin(core::Time::elapsed + transform(3, 0)) * input[i].position.y * 200);
            out[i].color = Lerp(input[i].color, ctx.background, SimpleFog(out[i].position) * input[i].color.a);
        }
        return out;
    }

    inline OutputVertices FishShader(RenderingContext& ctx, const InputVertices input, const math::Mat4x4& transform = math::Mat4x4::Identity())
    {
        const auto mvp = transform;
        auto out = ctx.allocator.PushArrayNonZero<VertexPC>(input.Size());
        for (size_t i = 0; i < input.Size(); i++)
        {
            out[i].position = Camera::TransformPosition(mvp, input[i].position);
            out[i].color = Lerp(input[i].color, ctx.background, SimpleFog(out[i].position) * input[i].color.a);
        }
        return out;
    }

    inline OutputVertices BackgroundShader(RenderingContext& ctx, const InputVertices input, const math::Mat4x4& transform = math::Mat4x4::Identity())
    {
        const auto mvp = ctx.camera.view_projection * transform;
        auto out = ctx.allocator.PushArrayNonZero<VertexPC>(input.Size());
        for (size_t i = 0; i < input.Size(); i++)
        {
            out[i].position = Camera::TransformPosition(mvp, input[i].position);
            out[i].color = Lerp(input[i].color, ctx.background, BackgroundFog(out[i].position));
        }
        return out;
    }
}
