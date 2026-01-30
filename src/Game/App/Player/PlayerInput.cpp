#include "PlayerInput.h"

#include "app.h"

namespace iris::app::player
{
    using namespace math;

    Vec3 PlayerInput::GetMovementInput()
    {
        Vec3 input;

        // Gamepad Input
        input.x = App::GetController().GetLeftThumbStickX();
        input.z = -App::GetController().GetLeftThumbStickY();

        // Keyboard Input
        if (App::IsKeyPressed(App::KEY_D))
        {
            input.x = 1;
        }
        if (App::IsKeyPressed(App::KEY_A))
        {
            input.x = -1;
        }
        if (App::IsKeyPressed(App::KEY_W))
        {
            input.z = -1;
        }
        if (App::IsKeyPressed(App::KEY_S))
        {
            input.z = 1;
        }

        // Vertical movement
        if (App::IsKeyPressed(App::KEY_Q) || App::GetController().CheckButton(App::BTN_LBUMPER, false))
        {
            input.y = -1;
        }
        if (App::IsKeyPressed(App::KEY_E) || App::GetController().CheckButton(App::BTN_RBUMPER, false))
        {
            input.y = 1;
        }

        return input.Normalized();
    }

    Vec2 PlayerInput::GetAimInput()
    {
        Vec2 input;

        input.x = -App::GetController().GetRightThumbStickX();
        input.y = invert_y_axis ? App::GetController().GetRightThumbStickY() : -App::GetController().GetRightThumbStickY();

        // Gamepad input crossed minimum threshold
        if (input.LengthSquared() > 0.1)
        {
            return input * gamepad_sensitivity;
        }

        const auto previous_position = previous_mouse_position;

        Vec2 mouse_position;
        App::GetMousePos(mouse_position.x, mouse_position.y);
#if APP_USE_VIRTUAL_RES
        APP_VIRTUAL_TO_NATIVE_COORDS(mouse_position.x, mouse_position.y)
#endif
        previous_mouse_position = mouse_position;

        // Mouse is out of screen bounds, ignore
        if (mouse_position.x < -1 || mouse_position.x > 1 || mouse_position.y < -1 || mouse_position.y > 1)
        {
            return input;
        }

        auto delta = (previous_position - mouse_position);
        if (invert_y_axis) {
            delta.y = -delta.y;
        }

        delta.ClampMagnitude(1);
        return delta * mouse_sensitivity;
    }
}
