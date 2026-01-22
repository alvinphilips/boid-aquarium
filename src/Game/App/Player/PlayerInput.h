#pragma once

#ifndef IRIS_APP_PLAYER_INPUT_H
#define IRIS_APP_PLAYER_INPUT_H

#include "app.h"
#include "Core/Math/Vectors.h"

namespace iris::app::player
{
    /// Player movement and aim, as well as related settings
    struct PlayerInput
    {
        /// Lateral, Vertical, Forward movement multipliers
	    static constexpr core::math::Vec3 MovementSpeeds = {0.4, 0.3, 0.5};

        /// Get Player Position inputs
        static core::math::Vec3 GetMovementInput();
        /// Get Look inputs
        static core::math::Vec2 GetAimInput();

        // Settings (not currently adjustable in-game)
        inline static core::math::Vec2 gamepad_sensitivity = {100, 50};
        inline static core::math::Vec2 mouse_sensitivity = {3000, 3500};
        inline static bool invert_y_axis;

        inline static core::math::Vec2 previous_mouse_position;
    };
}

#endif
