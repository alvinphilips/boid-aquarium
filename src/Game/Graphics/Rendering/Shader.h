#pragma once

#ifndef IRIS_GRAPHICS_RENDERING_SHADER_H
#define IRIS_GRAPHICS_RENDERING_SHADER_H

#include "RenderingContext.h"
#include "Core/IrisTime.h"
#include "Core/Memory/Memory.h"
#include "Graphics/Data/Vertex.h"

namespace iris::graphics::rendering
{
    using namespace iris::core::memory;
    using namespace iris::graphics::data;

    using VertexShader = Span<VertexPC>(*)(RenderingContext& context, ReadOnlySpan<VertexPC> input, const Mat4x4& transform);

    /// Simple fog based on the final z position [-1, 1]
    constexpr float SimpleFog(const Vec4& final_position)
    {
        const auto x = Clamp01(final_position.z / final_position.w);
        return x * x * x * x;
    }

    constexpr float BackgroundFog(const Vec4& final_position)
    {
        const auto x = Clamp01(final_position.z / final_position.w);
        return x * x;
    }

    inline Span<VertexPC> DefaultUnlit(RenderingContext& ctx, const ReadOnlySpan<VertexPC> input, const Mat4x4& transform = Mat4x4::Identity())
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

    inline Span<VertexPC> SeaweedShader(RenderingContext& ctx, const ReadOnlySpan<VertexPC> input, const Mat4x4& transform = Mat4x4::Identity())
    {
        const auto mvp = ctx.camera.view_projection * transform;;
        auto out = ctx.allocator.PushArrayNonZero<VertexPC>(input.Size());
        for (size_t i = 0; i < input.Size(); i++)
        {
            out[i].position = Camera::TransformPosition(mvp, input[i].position) + (Vec3::Right().Expand() * std::sin(core::Time::elapsed + transform(3, 0)) * input[i].position.y * 200);
            out[i].color = Lerp(input[i].color, ctx.background, SimpleFog(out[i].position) * input[i].color.a);
        }
        return out;
    }

    inline Span<VertexPC> FishShader(RenderingContext& ctx, const ReadOnlySpan<VertexPC> input, const Mat4x4& transform = Mat4x4::Identity())
    {
        const auto mvp = ctx.camera.view_projection * transform;
        auto out = ctx.allocator.PushArrayNonZero<VertexPC>(input.Size());
        for (size_t i = 0; i < input.Size(); i++)
        {
            out[i].position = Camera::TransformPosition(mvp, input[i].position);
            out[i].color = Lerp(input[i].color, ctx.background, SimpleFog(out[i].position) * input[i].color.a);
        }
        return out;
    }

    inline Span<VertexPC> BackgroundShader(RenderingContext& ctx, const ReadOnlySpan<VertexPC> input, const Mat4x4& transform = Mat4x4::Identity())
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

#endif
