#pragma once

#ifndef IRIS_GRAPHICS_CAMERA_H
#define IRIS_GRAPHICS_CAMERA_H

#include "Core/Math/Matrix.h"

namespace iris::graphics::rendering
{
    using namespace iris::core::math;

    struct Camera
    {
        Mat4x4 view = Mat4x4::Identity();
        Mat4x4 projection = Mat4x4::Identity();
        Mat4x4 view_projection = Mat4x4::Identity();

        static Camera Perspective(const float fov_y, const float aspect, const float z_near, const float z_far)
        {
            Camera cam;

            cam.projection = Mat4x4::Perspective(fov_y, aspect, z_near, z_far);
            cam.UpdateViewProjection();

            return cam;
        }

        constexpr void UpdateViewProjection()
        {
            view_projection = projection * view;
        }

        [[nodiscard]] constexpr Vec4 TransformPosition(const Vec4& input) const {
            auto position = view_projection * input;
#if APP_USE_VIRTUAL_RES
            APP_NATIVE_TO_VIRTUAL_COORDS(position.x, position.y);
#endif
            return position;
        }
    };
}

#endif
