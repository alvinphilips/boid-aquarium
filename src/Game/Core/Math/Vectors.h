#pragma once

#ifndef IRIS_CORE_MATH_VECTORS_H
#define IRIS_CORE_MATH_VECTORS_H

#include <type_traits>
#include <cmath>
#include <cstdint>

#include "Core/Core.h"

namespace iris::core::math
{
    template <typename T, size_t N>
    using is_valid_vec_t = std::enable_if_t<std::is_arithmetic_v<T> && (N > 0)>;

    template <typename T>
    inline constexpr size_t align_to_simd_size = alignof(T) * 4 > 16 ? alignof(T) * 4 : 16;

#pragma region Vector Storage (Specializations for 2D, 3D, and 4D)
    template <typename T, size_t N, typename = is_valid_vec_t<T, N>>
    struct VecData {
        T data[N];

        constexpr VecData() : data{} {}
        explicit constexpr VecData(const T value) : data{}
        {
            for (size_t i = 0; i < N; i++)
            {
                data[i] = value;
            }
        }

        struct Initializer { T data[N]; };
        explicit constexpr VecData(Initializer init) : data{}
        {
            for (size_t i = 0; i < N; i++)
            {
                this->data[i] = init.data[i];
            }
        }
    };

    template <typename T>
    struct VecData<T, 2, is_valid_vec_t<T, 2>>
    {
        union
        {
            T data[2];
            struct { T x, y; };
        };
        constexpr VecData(): data{static_cast<T>(0), static_cast<T>(0)} {}
        explicit constexpr VecData(const T value): data{value, value} {}

        struct Initializer { T x, y; };
        explicit constexpr VecData(Initializer init) : data{init.x, init.y} {}
    };

    template <typename T>
    struct alignas(align_to_simd_size<T>) VecData<T, 3, is_valid_vec_t<T, 3>>
    {
        union
        {
            T data[3];
            struct { T x, y, z; };
        };
        constexpr VecData(): data{static_cast<T>(0), static_cast<T>(0), static_cast<T>(0)} {}
        explicit constexpr VecData(const T value): data{value, value, value} {}
        struct Initializer { T x, y, z; };
        explicit constexpr VecData(Initializer init) : data{init.x, init.y, init.z} {}
    };

    template <typename T>
    struct alignas(align_to_simd_size<T>) VecData<T, 4, is_valid_vec_t<T, 4>>
    {
        union
        {
            T data[4];
            struct { T x, y, z, w; };
        };
        constexpr VecData(): data{static_cast<T>(0), static_cast<T>(0), static_cast<T>(0), static_cast<T>(0)} {}
        explicit constexpr VecData(const T value): data{value, value, value, value} {}
        struct Initializer { T x, y, z, w; };
        explicit constexpr VecData(Initializer init) : data{init.x, init.y, init.z, init.w} {}
    };
#pragma endregion

#pragma region Vector Directions - 2D and 3D
    template <typename T, size_t N, typename Vec>
    struct VecDirections {};

    template <typename T, typename Vec>
    struct VecDirections<T, 2, Vec>
    {
        static constexpr Vec UnitX() { return Vec{static_cast<T>(1), static_cast<T>(0)}; }
        static constexpr Vec UnitY() { return Vec{static_cast<T>(0), static_cast<T>(1)}; }

        static constexpr Vec Right() { return UnitX(); }
        static constexpr Vec Left() { return -UnitX(); }
        static constexpr Vec Up() { return UnitY(); }
        static constexpr Vec Down() { return -UnitY(); }
    };

    template <typename T, typename Vec>
    struct VecDirections<T, 3, Vec>
    {
        static constexpr Vec UnitX() { return Vec{static_cast<T>(1), static_cast<T>(0), static_cast<T>(0)}; }
        static constexpr Vec UnitY() { return Vec{static_cast<T>(0), static_cast<T>(1), static_cast<T>(0)}; }
        static constexpr Vec UnitZ() { return Vec{static_cast<T>(0), static_cast<T>(0), static_cast<T>(1)}; }

        static constexpr Vec Right() { return UnitX(); }
        static constexpr Vec Left() { return -UnitX(); }
        static constexpr Vec Up() { return UnitY(); }
        static constexpr Vec Down() { return -UnitY(); }
        static constexpr Vec Forward() { return UnitZ(); }
        static constexpr Vec Back() { return -UnitZ(); }
    };
#pragma endregion

    template <typename T, size_t N, typename = is_valid_vec_t<T, N>>
    struct Vector : VecData<T, N>, VecDirections<T, N, Vector<T, N>>
    {
        using storage_type = VecData<T, N>;
        using normalized_value_t = std::conditional_t<std::is_floating_point_v<T>, T, float>;
        using normalized_vec_t = Vector<normalized_value_t, N>;

        constexpr static size_t size = N;

        constexpr Vector() : storage_type() {}
        explicit constexpr Vector(T value) : storage_type(value) {}
        
        template <typename... Args, typename = std::enable_if_t<sizeof...(Args) == N
                && (std::is_convertible_v<Args, T> && ...)
                && (std::is_floating_point_v<T> || (!std::is_floating_point_v<Args> && ...))>>
        constexpr Vector(Args... args)
            : storage_type(typename storage_type::Initializer({static_cast<T>(args)...})) {}

        template <typename U, typename = std::enable_if_t<std::is_convertible_v<T, U>>>
        explicit constexpr operator Vector<U, N>() const
        {
            Vector<U, N> result;

            for (size_t i = 0; i < size; i++)
            {
                result[i] = static_cast<U>(this->data[i]);
            }

            return result;
        }

        // Direct, unchecked access (in release)
        constexpr T& operator[](size_t i)
        {
            IRIS_ASSERT(i < N, "Argument out of Range!");
            return this->data[i];
        }

        constexpr const T& operator[](size_t i) const
        {
            IRIS_ASSERT(i < N, "Argument out of Range!");
            return this->data[i];
        }

        // Safe accessors
        [[nodiscard]] constexpr T* At(size_t i) noexcept
        {
            if (i >= size)
            {
                return nullptr;
            }

            return &this->data[i];
        }

        [[nodiscard]] constexpr const T* At(size_t i) const noexcept
        {
            if (i >= size)
            {
                return nullptr;
            }

            return &this->data[i];
        }

        constexpr Vector& operator+=(const Vector& v)
        {
            for (size_t i = 0; i < size; i++)
            {
                this->data[i] += v.data[i];
            }

            return *this;
        }

        constexpr Vector& operator-=(const Vector& v)
        {
            for (size_t i = 0; i < size; i++)
            {
                this->data[i] -= v.data[i];
            }

            return *this;
        }

        constexpr Vector& operator*=(const Vector& v)
        {
            for (size_t i = 0; i < size; i++)
            {
                this->data[i] *= v.data[i];
            }

            return *this;
        }

        constexpr Vector& operator/=(const Vector& v)
        {
            for (size_t i = 0; i < size; i++)
            {
                this->data[i] /= v.data[i];
            }

            return *this;
        }

        constexpr Vector& operator*=(const T value)
        {
            for (size_t i = 0; i < size; i++)
            {
                this->data[i] *= value;
            }

            return *this;
        }

        constexpr Vector& operator/=(const T value)
        {
            for (size_t i = 0; i < size; i++)
            {
                this->data[i] /= value;
            }

            return *this;
        }

        constexpr Vector operator-() const
        {
            auto result = Zero();

            for (size_t i = 0; i < size; i++)
            {
                result[i] = -this->data[i];
            }

            return result;
        }

        constexpr Vector operator+(const Vector& v) const
        {
            auto result = *this;
            result += v;
            return result;
        }

        constexpr Vector operator-(const Vector& v) const
        {
            auto result = *this;
            result -= v;
            return result;
        }

        constexpr Vector operator*(const Vector& v) const
        {
            auto result = *this;
            result *= v;
            return result;
        }

        constexpr Vector operator/(const Vector& v) const
        {
            auto result = *this;
            result /= v;
            return result;
        }

        constexpr Vector operator*(const T value) const
        {
            auto result = *this;
            result *= value;
            return result;
        }

        constexpr Vector operator/(const T value) const
        {
            auto result = *this;
            result /= value;
            return result;
        }

        [[nodiscard]] constexpr T Dot(const Vector& v) const
        {
            auto result = static_cast<T>(0);
            for (size_t i = 0; i < size; i++)
            {
                result += this->data[i] * v.data[i];
            }

            return result;
        }

        /// Calculate the 'Wedge' product (for 2D Vectors).
        template <size_t M = N, typename = std::enable_if_t<M == 2>>
        [[nodiscard]] constexpr T Wedge(const Vector<T, 2>& other) const
        {
            static_assert(M <= N); // Allow this Vector to 'pretend' to be 2D if we are N > 2
            return this->data[0] * other.data[1] - this->data[1] * other.data[0];
        }

        /// Calculate the Cross-product (for 3D Vectors).
        template <size_t M = N, typename = std::enable_if_t<M == 3>>
        [[nodiscard]] constexpr Vector<T, 3> Cross(const Vector<T, 3>& other) const
        {
            static_assert(M <= N); // Allow this Vector to 'pretend' to be 3D if we are N > 3
            return {
                this->data[1] * other.data[2] - this->data[2] * other.data[1],
                this->data[2] * other.data[0] - this->data[0] * other.data[2],
                this->data[0] * other.data[1] - this->data[1] * other.data[0]
            };
        }

        [[nodiscard]] constexpr T LengthSquared() const { return this->Dot(*this); }

        [[nodiscard]] normalized_value_t Length() const
        {
            auto length_squared = LengthSquared();
            // NOTE: std::sqrt is NOT constexpr in C++17 :(
            return std::sqrt(static_cast<normalized_value_t>(length_squared));
        }

        [[nodiscard]] normalized_vec_t Normalized() const
        {
            normalized_vec_t result = *this;
            normalized_value_t length = Length();

            if (length == static_cast<normalized_value_t>(0))
            {
                return result;
            }

            return result / length;
        }

        template <typename U = T, typename = std::enable_if_t<std::is_floating_point_v<U>>>
        void Normalize()
        {
            normalized_value_t length = Length();
            if (length != static_cast<normalized_value_t>(0))
            {
                *this /= length;
            }
        }

        template <typename U = T, typename = std::enable_if_t<std::is_floating_point_v<U>>>
        void ClampMagnitude(float max)
        {
            auto length_squared = LengthSquared();
            if (length_squared > max * max)
            {
                *this = Normalized() * max;
            }
        }

        template <size_t M = N - 1, typename = std::enable_if_t<(M > 0)>>
        [[nodiscard]] constexpr Vector<T, M> Truncate() const
        {
            // We must be smaller than our current size (N)
            static_assert(M < N);

            Vector<T, M> result;
            for (size_t i = 0; i < M; i++)
            {
                result[i] = this->data[i];
            }

            return result;
        }

        template <size_t M = N - 1, typename = std::enable_if_t<(M > 1)>>
        [[nodiscard]] constexpr Vector<T, M> ProjectOrZero() const
        {
            static_assert(M < N);

            Vector<T, M> result;
            const auto w = this->data[size - 1];
            const auto inv_w = w == static_cast<T>(0) ? static_cast<T>(0) : static_cast<T>(1) / w;

            for (size_t i = 0; i < M; i++)
            {
                result[i] = this->data[i] * inv_w;
            }

            return result;
        }

        template <size_t M = N + 1, typename = std::enable_if_t<(M > N)>>
        [[nodiscard]] constexpr Vector<T, M> Expand(const T with_value = static_cast<T>(0)) const
        {
            Vector<T, M> result;

            // Copy components from this Vector
            for (size_t i = 0; i < N; i++)
            {
                result[i] = this->data[i];
            }

            // Set remaining values to with_value
            for (size_t i = N; i < M; ++i)
            {
                result[i] = with_value;
            }

            return result;
        }

        static constexpr Vector Zero() {
            // Default constructor sets all elements to zero
            return Vector();
        }

        static constexpr Vector One() { return Vector(static_cast<T>(1)); }
    };

    template <typename T, size_t N>
    static Vector<T, N> operator*(const T value, const Vector<T, N>& v)
    {
        return v * value;
    }

    template <typename T, size_t N>
    static Vector<T, N> operator/(const T value, const Vector<T, N>& v)
    {
        return v / value;
    }

#pragma region Vector Typedefs
    using Vec2 = Vector<float, 2>;
    using Vec3 = Vector<float, 3>;
    using Vec4 = Vector<float, 4>;
    using Vec2Int = Vector<int32_t, 2>;
    using Vec3Int = Vector<int32_t, 3>;
    using Vec4Int = Vector<int32_t, 4>;

    static_assert(alignof(Vec3) == 16, "Vec3 should be 16-byte aligned for SIMD.");
    static_assert(sizeof(Vec3) == 16, "Vec3 should be padded to 16 bytes.");
    static_assert(alignof(Vec4) == 16, "Vec4 should be 16-byte aligned for SIMD.");
    static_assert(sizeof(Vec4) == 16, "Vec4 should be 16 bytes.");
#pragma endregion
}

#endif
