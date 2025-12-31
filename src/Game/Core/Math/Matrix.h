#pragma once

#ifndef IRIS_CORE_MATH_MATRIX_H
#define IRIS_CORE_MATH_MATRIX_H

#include "Vectors.h"

namespace iris::core::math
{

    template <size_t R, size_t C>
    using is_valid_mat_size = std::enable_if_t<R <= 4 && C <= 4>;

    template <size_t R, size_t C, typename = is_valid_mat_size<R, C>>
    struct Matrix
    {
        alignas(16) union
        {
            Vec4 columns[4];
            float data[16]{};
        };

        explicit constexpr Matrix() {}

        template <typename... Args, typename = std::enable_if_t<(std::is_convertible_v<Args, float> && ...) && sizeof...(Args) == R * C>>
        explicit constexpr Matrix(Args... args)
        {
            float values[] = { static_cast<float>(args)... };
            for (size_t r = 0; r < R; ++r)
            {
                for (size_t c = 0; c < C; ++c)
                {
                    data[c * 4 + r] = values[r * C + c];
                }
            }
        }

        template <size_t S>
        constexpr Matrix<R, S> operator*(const Matrix<C, S>& other) const
        {
            Matrix<R, S> result;

            return result;
        }

        constexpr float operator()(const size_t r, const size_t c) const
        {
            // TODO: ensure r < R and c < C
            return data[c * 4 + r];
        }

        static constexpr Matrix Identity()
        {
            Matrix result;
            result.data[0] = 1.0f;
            result.data[5] = 1.0f;
            result.data[10] = 1.0f;
            result.data[15] = 1.0f;
            return result;
        }
    };

    using Matrix3x3 = Matrix<3, 3>;
    using Matrix3x4 = Matrix<3, 4>;
    using Matrix4x3 = Matrix<4, 3>;
    using Matrix4x4 = Matrix<4, 4>;

    struct MatrixUtils
    {
        static constexpr Matrix4x4 ProjectionMatrix()
        {

        }
    };
}

#endif