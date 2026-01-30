#pragma once

#include "Math/Matrix.h"

namespace iris::graphics
{
    struct Camera
    {
        math::Mat4x4 view = math::Mat4x4::Identity();
        math::Mat4x4 projection = math::Mat4x4::Identity();
        math::Mat4x4 view_projection = math::Mat4x4::Identity();

        static Camera Perspective(const float fov_y, const float aspect, const float z_near, const float z_far)
        {
            Camera cam;

            cam.projection = math::Mat4x4::Perspective(fov_y, aspect, z_near, z_far);
            cam.UpdateViewProjection();

            return cam;
        }

        constexpr void UpdateViewProjection()
        {
            view_projection = projection * view;
        }

        static constexpr math::Vec4 TransformPosition(const math::Mat4x4& mvp, const math::Vec4& input) {
            auto position = mvp * input;
#if APP_USE_VIRTUAL_RES
            APP_NATIVE_TO_VIRTUAL_COORDS(position.x, position.y);
#endif
            return position;
        }
    };
}
