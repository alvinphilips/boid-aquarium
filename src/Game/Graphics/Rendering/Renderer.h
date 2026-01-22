#pragma once

#ifndef IRIS_GRAPHICS_RENDERING_RENDERER_H
#define IRIS_GRAPHICS_RENDERING_RENDERER_H

#include "app.h"
#include "Shader.h"
#include "Graphics/Data/Mesh.h"

namespace iris::graphics::rendering
{
    using namespace iris::core::memory;
    using namespace iris::graphics::data;

    namespace InstancedDrawFlags {
        static constexpr uint32_t ShouldCull = 1 << 0;
    };

    struct InstancedDraw // 48 bytes
    {
        Span<VertexPNC> vertices;
        Span<Mat4x4> transforms;
        VertexShader shader = DefaultUnlit;
        uint32_t count;
        uint32_t flags; // InstancedDrawFlags

        InstancedDraw(Span<VertexPNC> vertices, Span<Mat4x4> transforms, VertexShader shader = DefaultUnlit, const uint32_t flags = 0)
            : vertices(vertices), transforms(transforms), shader(shader), count(transforms.Size()), flags(flags) {}
        InstancedDraw(Span<VertexPNC> vertices, Span<Mat4x4> transforms, const uint32_t count,
                      VertexShader shader = DefaultUnlit, const uint32_t flags = 0)
                      : vertices(vertices), transforms(transforms), shader(shader), count(count), flags(flags) {}
    };

    struct Renderer
    {
        RenderingContext ctx;

        explicit Renderer(const size_t reserve) : ctx(reserve) {}

        void SubmitMeshInstanced(const Mesh& mesh, const ReadOnlySpan<Mat4x4> matrices, const VertexShader& shader = DefaultUnlit)
        {
            // TODO: this should ideally be handled in a mesh import -> optimization stage
            const auto input = ReadOnlySpan<VertexPNC>(reinterpret_cast<const VertexPNC*>(mesh.faces.data()), mesh.faces.size() * 3);
            SubmitVerticesInstanced(input, matrices, shader);
        }

        void SubmitMesh(const Mesh& mesh, const Mat4x4& object = Mat4x4::Identity(), const VertexShader& shader = DefaultUnlit)
        {
            // TODO: this should ideally be handled in a mesh import -> optimization stage
            const auto input = ReadOnlySpan<VertexPNC>(reinterpret_cast<const VertexPNC*>(mesh.faces.data()), mesh.faces.size() * 3);
            SubmitVertices(input, object, shader);
        }

        void SubmitVerticesInstanced(const ReadOnlySpan<VertexPNC> input, const ReadOnlySpan<Mat4x4> matrices, const VertexShader& shader = DefaultUnlit)
        {
            for (const auto& mat : matrices)
            {
                auto to_draw = shader(ctx, input, mat);
                DrawTriangleList(to_draw.ReadOnly());
            }
        }

        void SubmitVertices(const ReadOnlySpan<VertexPNC> input, const Mat4x4& object = Mat4x4::Identity(), const VertexShader& shader = DefaultUnlit)
        {
            const auto to_draw = shader(ctx, input, object);
            DrawTriangleList(to_draw.ReadOnly());
        }

        static void DrawTriangleList(ReadOnlySpan<VertexPC> to_draw)
        {
            for (size_t i = 0; i < to_draw.Size(); i += 3)
            {
                const auto& v1 = to_draw[i];
                const auto& v2 = to_draw[i + 1];
                const auto& v3 = to_draw[i + 2];
                App::DrawTriangle(
                    v1.position.x, v1.position.y, v1.position.z, v1.position.w,
                    v2.position.x, v2.position.y, v2.position.z, v2.position.w,
                    v3.position.x, v3.position.y, v3.position.z, v3.position.w,
                    v1.color.r, v1.color.g, v1.color.b,
                    v2.color.r, v2.color.g, v2.color.b,
                    v3.color.r, v3.color.g, v3.color.b
                    );
            }
        }
    };
}

#endif
