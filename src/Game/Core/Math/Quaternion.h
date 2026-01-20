#pragma once

#ifndef IRIS_CORE_MATH_QUATERNION_H
#define IRIS_CORE_MATH_QUATERNION_H

#include "Common.h"
#include "Vectors.h"

namespace iris::core::math
{
    /// Float-based Quaternion
    struct alignas(16) Quaternion {
        float w, x, y, z;

        constexpr Quaternion() : w(1), x(0), y(0), z(0) {}
        explicit constexpr Quaternion(const float w, const float x, const float y, const float z)
            : w(w), x(x), y(y), z(z) {}
        explicit constexpr Quaternion(const float w, const Vec3& vec3)
            : w(w), x(vec3.x), y(vec3.y), z(vec3.z) {}
        explicit constexpr Quaternion(const Vec4& vec4)
            : w(vec4.w), x(vec4.x), y(vec4.y), z(vec4.z) {}

        constexpr Quaternion operator*(const Quaternion& rhs) const
        {
            Quaternion res;

            res.w = this->w * rhs.w - this->x * rhs.x - this->y * rhs.y - this->z * rhs.z;
            res.x = this->w * rhs.x + this->x * rhs.w + this->y * rhs.z - this->z * rhs.y;
            res.y = this->w * rhs.y + this->y * rhs.w + this->z * rhs.x - this->x * rhs.z;
            res.z = this->w * rhs.z + this->z * rhs.w + this->x * rhs.y - this->y * rhs.x;

            return res;
        }

        constexpr Quaternion& operator*=(const Quaternion& other)
        {
            *this = *this * other;
            return *this;
        }

        [[nodiscard]] constexpr Quaternion Conjugate() const
        {
            return Quaternion(w, -x, -y, -z);
        }

        [[nodiscard]] constexpr Vec3 Rotate(const Vec3& in) const
        {
            const Quaternion quat_in(0, in);
            const Quaternion res = *this * quat_in * Conjugate();

            return Vec3{res.x, res.y, res.z};
        }

        [[nodiscard]] float Magnitude() const
        {
            // NOTE: std::sqrt is NOT constexpr in C++17
            return std::sqrt(w * w + x * x + y * y + z * z);
        }

        void Normalize()
        {
            if (const float mag = this->Magnitude(); mag > 0.0f)
            {
                const float inv_mag = 1.0f / mag;

                w *= inv_mag;
                x *= inv_mag;
                y *= inv_mag;
                z *= inv_mag;
            }
        }

        [[nodiscard]] Quaternion Normalized() const
        {
            Quaternion res = *this;
            res.Normalize();
            return res;
        }

        [[nodiscard]] static Quaternion LookAt(const Vec3& forward, const Vec3& up = Vec3::Up())
        {
            const auto to = forward.Normalized();
            constexpr auto from = Vec3::Forward();

            const auto dot = from.Dot(to);
            if (dot < -1) return AxisAngle(up, 180);
            if (dot > 1) return Identity();

            const auto axis = from.Cross(to).Normalized();
            const auto angle = Rad2Deg(std::acos(dot));

            return AxisAngle(axis, angle);
        }

        static Quaternion Euler(const float roll_degrees, const float pitch_degrees, const float yaw_degrees)
        {
            const auto roll = Deg2Rad(roll_degrees);
            const auto pitch = Deg2Rad(pitch_degrees);
            const auto yaw = Deg2Rad(yaw_degrees);

            const auto cr = std::cos(roll * 0.5f);
            const auto sr = std::sin(roll * 0.5f);
            const auto cp = std::cos(pitch * 0.5f);
            const auto sp = std::sin(pitch * 0.5f);
            const auto cy = std::cos(yaw * 0.5f);
            const auto sy = std::sin(yaw * 0.5f);

            return Quaternion(
                cr * cp * cy + sr * sp * sy,
                sr * cp * cy - cr * sp * sy,
                cr * sp * cy + sr * cp * sy,
                cr * cp * sy - sr * sp * cy
            );
        }

        static Quaternion AxisAngle(const Vec3& axis, const float angle_degrees)
        {
            const float half_angle = Deg2Rad(angle_degrees) * 0.5f;

            return Quaternion(std::cos(half_angle), axis * std::sin(half_angle));
        }

        static constexpr Quaternion Identity() { return Quaternion{1, 0, 0, 0}; }
    };
}

#endif
