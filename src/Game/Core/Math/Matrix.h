#pragma once

#ifndef IRIS_CORE_MATH_MATRIX_H
#define IRIS_CORE_MATH_MATRIX_H

#include "Common.h"
#include "Vectors.h"

namespace iris::core::math
{
    /// R and C must both be in [0, 4]
    template <size_t R, size_t C>
    using is_valid_mat_size = std::enable_if_t<R <= 4 && C <= 4 && (R > 0) && (C > 0)>;

    template <size_t R, size_t C, typename Mat>
    struct MatrixUtils {};

    /// Affine Transformations
    template <typename Mat>
    struct MatrixUtils<3, 3, Mat>
    {
        static constexpr Mat Scale(const Vector<float, 3>& scale)
        {
            Mat result = Mat::Identity();
            result(0, 0) *= scale[0];
            result(1, 1) *= scale[1];
            result(2, 2) *= scale[2];
            return result;
        }

        static constexpr Mat Scale(const float scalar)
        {
            Mat result = Mat::Identity();
            result(0, 0) *= scalar;
            result(1, 1) *= scalar;
            result(2, 2) *= scalar;
            return result;
        }

        static constexpr Mat Rotation(const Vector<float, 3>& euler_angles)
        {
            Mat result = Mat::Identity();

            return result;
        }
    };

    /// Homogeneous Transformations
    template <typename Mat>
    struct MatrixUtils<4, 4, Mat> : MatrixUtils<3, 3, Mat>
    {
        constexpr Mat& self()
        {
            return static_cast<Mat&>(*this);
        }

        constexpr const Mat& self() const
        {
            return static_cast<const Mat&>(*this);
        }

        static constexpr Mat Translation(const Vector<float, 3>& translation)
        {
            Mat result = Mat::Identity();
            result(0, 3) = translation[0];
            result(1, 3) = translation[1];
            result(2, 3) = translation[2];
            return result;
        }

        [[nodiscard]] constexpr Vector<float, 3> GetTranslation() const
        {
            const auto& m = self();

            return Vector<float, 3>
            {
                m(0, 3),
                m(1, 3),
                m(2, 3)
            };
        }

        constexpr void SetTranslation(const Vector<float, 3>& translation)
        {
            auto& m = self();

            m(0, 3) = translation[0];
            m(1, 3) = translation[1];
            m(2, 3) = translation[2];
        }

        static Mat Perspective(const float fov_y, const float aspect, const float z_near, const float z_far)
        {
            Mat result;

            const float tan_half_fov_y = std::tanf(Deg2Rad(fov_y * 0.5f));

            result(0, 0) = 1.0f / (aspect * tan_half_fov_y);
            result(1, 1) = 1.0f / tan_half_fov_y;
            result(2, 2) = -(z_far + z_near) / (z_far - z_near);
            result(2, 3) = -(2 * z_far * z_near) / (z_far - z_near);
            result(3, 2) = -1;
            result(3, 3) = 1;

            return result;
        }
    };

    template <size_t R, size_t C, typename = is_valid_mat_size<R, C>>
    struct Matrix : MatrixUtils<R, C, Matrix<R, C>>
    {
        static constexpr size_t rows = R;
        static constexpr size_t cols = C;

        static constexpr size_t min_dimension = R < C ? R : C;
        static constexpr size_t max_dimension = R > C ? R : C;

        using row_vector_t = Vector<float, cols>;
        using column_vector_t = Vector<float, rows>;

        // data layout (element to index)
        // | 0 | 4 |  8 | 12 |
        // | 1 | 5 |  9 | 13 |
        // | 2 | 6 | 10 | 14 |
        // | 3 | 7 | 11 | 15 |
        alignas(16) float data[16];

        constexpr Matrix() : data{} {}

        template <typename... Args, typename = std::enable_if_t<(std::is_convertible_v<Args, float> && ...) && sizeof...(Args) == R * C>>
        constexpr Matrix(Args... args) : data{}
        {
            float values[] = { static_cast<float>(args)... };
            for (size_t r = 0; r < R; r++)
            {
                for (size_t c = 0; c < C; c++)
                {
                    data[c * 4 + r] = values[r * C + c];
                }
            }
        }

        // Element Accessors - NO CHECKS
        constexpr float& operator()(const size_t r, const size_t c) { return data[c * 4 + r]; }
        constexpr const float& operator()(const size_t r, const size_t c) const { return data[c * 4 + r]; }

        [[nodiscard]] constexpr float* At(const size_t r, const size_t c)
        {
            if (r >= rows || c >= cols)
            {
                return nullptr;
            }
            return &data[c * 4 + r];
        }

        [[nodiscard]] constexpr const float* At(const size_t r, const size_t c) const
        {
            if (r >= rows || c >= cols)
            {
                return nullptr;
            }
            return &data[c * 4 + r];
        }

        constexpr row_vector_t GetRowUnchecked(const size_t r) const
        {
            row_vector_t result;
            for (size_t i = 0; i < cols; i++)
            {
                result[i] = (*this)(r, i);
            }
            return result;
        }

        constexpr column_vector_t GetColumnUnchecked(const size_t c) const
        {
            column_vector_t result;
            for (size_t i = 0; i < rows; i++)
            {
                result[i] = (*this)(i, c);
            }
            return result;
        }

        constexpr row_vector_t GetRow(const size_t r) const
        {
            if (r >= rows)
            {
                return row_vector_t::Zero();
            }
            return GetRowUnchecked(r);
        }

        constexpr column_vector_t GetColumn(const size_t c) const
        {
            if (c >= cols)
            {
                return column_vector_t::Zero();
            }
            return GetColumnUnchecked(c);
        }

        constexpr Matrix& operator*=(const float scalar)
        {
            for (size_t r = 0; r < R; r++)
            {
                for (size_t c = 0; c < C; c++)
                {
                    data[c * 4 + r] *= scalar;
                }
            }
            return *this;
        }

        constexpr Matrix operator*(const float scalar) const
        {
            Matrix res = *this;
            res *= scalar;
            return res;
        }

        template <size_t S, typename = is_valid_mat_size<R, S>>
        constexpr Matrix<R, S> operator*(const Matrix<C, S>& other) const
        {
            Matrix<R, S> result;

            for (size_t r = 0; r < rows; r++)
            {
                for (size_t c = 0; c < S; c++)
                {
                    float sum = 0;
                    for (size_t k = 0; k < cols; k++)
                    {
                        sum += (*this)(r, k) * other(k, c);
                    }
                    result(r, c) = sum;
                }
            }

            return result;
        }

        constexpr column_vector_t operator*(const Vector<float, C>& v) const
        {
            column_vector_t result = column_vector_t::Zero();
            for (size_t r = 0; r < rows; r++)
            {
                for (size_t c = 0; c < cols; c++)
                {
                    result[r] += (*this)(r, c) * v[c];
                }
            }
            return result;
        }

        static constexpr Matrix Identity()
        {
            Matrix result;
            for (size_t i = 0; i < min_dimension; i++)
            {
                result(i, i) = 1.0f;
            }
            return result;
        }
    };

    template <size_t R, size_t C>
    constexpr Matrix<R, C> operator*(const float scalar, const Matrix<R, C>& m)
    {
        Matrix res = m;
        res *= scalar;
        return res;
    }

    // Typedefs
    using Mat3x3 = Matrix<3, 3>;
    using Mat3x4 = Matrix<3, 4>;
    using Mat4x3 = Matrix<4, 3>;
    using Mat4x4 = Matrix<4, 4>;

    static_assert(sizeof(Mat3x3) == 64, "Mat3x3 should be 64 bytes.");
    static_assert(sizeof(Mat3x4) == 64, "Mat3x4 should be 64 bytes.");
    static_assert(sizeof(Mat4x3) == 64, "Mat4x3 should be 64 bytes.");
    static_assert(sizeof(Mat4x4) == 64, "Mat4x4 should be 64 bytes.");

    static_assert(alignof(Mat3x3) == 16, "Mat3x3 should 16-byte aligned for SIMD.");
    static_assert(alignof(Mat3x4) == 16, "Mat3x4 should 16-byte aligned for SIMD.");
    static_assert(alignof(Mat4x3) == 16, "Mat4x3 should 16-byte aligned for SIMD.");
    static_assert(alignof(Mat4x4) == 16, "Mat4x4 should 16-byte aligned for SIMD.");
}

#endif