#pragma once

#ifndef IRIS_COMPONENTS_TRANSFORM_H
#define IRIS_COMPONENTS_TRANSFORM_H

#include <Core/Math/Matrix.h>
#include <Core/Math/Vectors.h>

namespace iris::components
{
    class Transform
    {
    public:
        explicit constexpr Transform(): _data() {}

        [[nodiscard]] constexpr core::math::Vec3 GetPosition() const
        {
            return _data.GetColumn(3).Truncate();
        }

    private:
        core::math::Matrix4x4 _data;
    };
}

#endif