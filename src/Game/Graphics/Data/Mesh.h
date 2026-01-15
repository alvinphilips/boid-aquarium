#pragma once

#include <vector>

#include "Vertex.h"
#include "Core/Memory/Span.h"

namespace iris::graphics::data
{
    using namespace core::memory;

    /// Triangular Faces
    struct Face
    {
        VertexPNC vertices[3];

        explicit constexpr Face(const ReadOnlySpan<Vec3, 3> positions,
            const ReadOnlySpan<Vec3> normals = {},
            const ReadOnlySpan<Color> colors = {})
            : vertices {}
        {
            assert(positions.Size() == 3);
            for (int i = 0; i < 3; ++i)
            {
                vertices[i].position = positions[i].Expand<4>(1);
            }

            const auto default_normal = normals.GetWithDefault(0, CalculateFaceNormal());
            for (int i = 0; i < 3; ++i)
            {
                vertices[i].normal = normals.GetWithDefault(i, default_normal).Expand<4>(0);
            }

            const auto default_color = colors.GetWithDefault(0, Color::White());
            for (int i = 0; i < 3; ++i)
            {
                vertices[i].color = colors.GetWithDefault(i, default_color);
            }
        }

        [[nodiscard]] Vec3 CalculateFaceNormal() const
        {
            return (vertices[1].position - vertices[0].position)
                .Cross<3>((vertices[2].position - vertices[0].position).Truncate<3>())
                .Normalized();
        }
    };

    struct Mesh
    {
        explicit Mesh() = default;
        std::vector<Face> faces;

        [[nodiscard]] constexpr ReadOnlySpan<Face> GetFaces() const
        {
            return ReadOnlySpan<Face>(faces.data(), faces.size());
        }
    };

    struct Quad : Mesh
    {
        explicit Quad(const float side_length = 1, const Color color = Color::White())
            : Mesh()
        {
            const float half_length = side_length / 2;

            const Vec3 points[] = {
                Vec3 {-half_length, -half_length, 0},
                Vec3 {half_length, -half_length, 0},
                Vec3 {-half_length, half_length, 0},
                Vec3 {half_length, half_length, 0},
            };

            faces.emplace_back(Face{ReadOnlySpan<Vec3, 3>(points, 3), {}, ReadOnlySpan<Color>(&color, 1)});
            faces.emplace_back(Face{ReadOnlySpan<Vec3, 3>(points + 1, 3), {}, ReadOnlySpan<Color>(&color, 1)});
        }
    };
}
