#pragma once

#include "pch.h"
#include <GLFW/glfw3.h>
#include "Keycode.hpp"

namespace APEX
{
    enum class InputMode
    {
        Editor,
        Game
    };

    namespace Input
    {
        // Lifecycle
        void Init();
        void Update();
        void ResetState();

        // Mode & Consumption 
        void SetMode(InputMode mode);
        InputMode GetMode();
        void ConsumeKey(Key key);
        void ConsumeMouseButton(MouseButton button);

        // Keyboard Queries 
       bool IsKeyDown(Key key);        // True every frame while held
        bool IsKeyPressed(Key key);      // True ONLY on the frame pressed
        bool IsKeyReleased(Key key);     // True ONLY on the frame released

        // Mouse Button Queries 
        bool IsMouseDown(MouseButton button);
        bool IsMousePressed(MouseButton button);
        bool IsMouseReleased(MouseButton button);

        // Convenience Mouse Shortcuts
        bool LeftMouseDown();
        bool RightMouseDown();
        bool MiddleMouseDown();
        bool LeftMousePressed();
        bool RightMousePressed();
        bool MiddleMousePressed();

        // Mouse Position, Delta & Scroll Wheel
        float GetMouseX();
        float GetMouseY();
        float GetMouseOffsetX();
        float GetMouseOffsetY();
        float GetMouseWheelOffset();
        bool MouseWheelUp();
        bool MouseWheelDown();

        // Cursor Helpers 
        void DisableCursor();
        void HideCursor();
        void ShowCursor();
        void SetCursorPosition(double x, double y);
        void CenterMouseCursor();
    }
}
