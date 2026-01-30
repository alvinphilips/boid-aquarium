#pragma once

#include <Math/Vectors.h>

namespace iris::app::player
{
    struct Player
    {
        math::Vec3 position;
        math::Vec2 pitch_and_yaw;
    };
}
