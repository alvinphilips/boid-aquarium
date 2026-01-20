#pragma once

#ifndef IRIS_CORE_MATH_MATRIX_H
#define IRIS_CORE_MATH_MATRIX_H

#include "Common.h"
#include "Quaternion.h"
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

        static constexpr Mat Rotation(const Quaternion& q)
        {
            Mat result = Mat::Identity();

            const float x = q.x, y = q.y, z = q.z, w = q.w;

            const float xx = x * x;
            const float yy = y * y;
            const float zz = z * z;
            const float xy = x * y;
            const float xz = x * z;
            const float yz = y * z;
            const float wx = w * x;
            const float wy = w * y;
            const float wz = w * z;

            result(0, 0) = 1.0f - 2.0f * (yy + zz);
            result(0, 1) = 2.0f * (xy - wz);
            result(0, 2) = 2.0f * (xz + wy);
            result(1, 0) = 2.0f * (xy + wz);
            result(1, 1) = 1.0f - 2.0f * (xx + zz);
            result(1, 2) = 2.0f * (yz - wx);
            result(2, 0) = 2.0f * (xz - wy);
            result(2, 1) = 2.0f * (yz + wx);
            result(2, 2) = 1.0f - 2.0f * (xx + yy);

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

        static constexpr Mat RotationTranslation(const Quaternion& q, const Vec3& t = Vec3::Zero())
        {
            auto result = Mat::Rotation(q);
            result.SetTranslation(t);
            return result;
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

        constexpr Vec3 TransformDirection(const Vector<float, 3>& direction)
        {
            return (self() * direction.Expand<4>(0)).Truncate();
        }

        static Mat Perspective(const float fov_y, const float aspect, const float z_near, const float z_far)
        {
            Mat result = Mat::Identity();

            const float tan_half_fov_y = std::tanf(Deg2Rad(fov_y * 0.5f));

            result(0, 0) = 1.0f / (aspect * tan_half_fov_y);
            result(1, 1) = 1.0f / tan_half_fov_y;
            result(2, 2) = -(z_far + z_near) / (z_far - z_near);
            result(2, 3) = -(2 * z_far * z_near) / (z_far - z_near);
            result(3, 2) = -1;
            result(3, 3) = 0;

            return result;
        }

        static Mat View(const Vec3& forward, const Vec3& translation = Vec3::Zero(), const Vec3& world_up = Vec3::Up())
        {
            Mat result = Mat::Identity();
            auto right = world_up.Cross(forward).Normalized();
            auto up = forward.Cross(right).Normalized();

            result(0, 0) = right.x;
            result(0, 1) = right.y;
            result(0, 2) = right.z;

            result(1, 0) = up.x;
            result(1, 1) = up.y;
            result(1, 2) = up.z;

            result(2, 0) = forward.x;
            result(2, 1) = forward.y;
            result(2, 2) = forward.z;

            result(0, 3) = -right.Dot(translation);
            result(1, 3) = -up.Dot(translation);
            result(2, 3) = -forward.Dot(translation);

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

        // Element Accessors - no checks in release builds
        constexpr float& operator()(const size_t r, const size_t c)
        {
            IRIS_ASSERT(r < rows && c < cols, "Argument out of range");
            return data[c * 4 + r];
        }

        constexpr const float& operator()(const size_t r, const size_t c) const
        {
            IRIS_ASSERT(r < rows && c < cols, "Argument out of range");
            return data[c * 4 + r];
        }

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

        [[nodiscard]] constexpr row_vector_t GetRow(const size_t r) const
        {
            IRIS_ASSERT(r < R, "Row out of Range");
            row_vector_t result;
            for (size_t i = 0; i < cols; i++)
            {
                result[i] = (*this)(r, i);
            }
            return result;
        }

        [[nodiscard]] constexpr column_vector_t GetColumn(const size_t c) const
        {
            IRIS_ASSERT(c < C, "Column out of Range");
            column_vector_t result;
            for (size_t i = 0; i < rows; i++)
            {
                result[i] = (*this)(i, c);
            }
            return result;
        }

        /// Returns copy of row r, or zero vector if out of range
        [[nodiscard]] constexpr row_vector_t GetRowSafe(const size_t r) const
        {
            if (r >= rows)
            {
                return row_vector_t::Zero();
            }
            return GetRow(r);
        }

        /// Returns copy of column c, or zero vector if out of range
        [[nodiscard]] constexpr column_vector_t GetColumnSafe(const size_t c) const
        {
            if (c >= cols)
            {
                return column_vector_t::Zero();
            }
            return GetColumn(c);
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