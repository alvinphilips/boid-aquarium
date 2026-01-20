#pragma once

#ifndef IRIS_APP_PLAYER_H
#define IRIS_APP_PLAYER_H

#include "Core/Math/Vectors.h"

namespace iris::app::player
{
    using namespace iris::core::math;

    struct Player
    {
        Vec3 position;
        Vec2 pitch_and_yaw;
    };
}

#endif
