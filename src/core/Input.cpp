#include "Input.hpp"
#include "Window.hpp"
#include "debug/Log.hpp"

namespace APEX
{
    namespace Input
    {
        namespace
        {
            constexpr int MAX_KEYS = GLFW_KEY_LAST + 1;
            constexpr int MAX_MOUSE_BUTTONS = GLFW_MOUSE_BUTTON_LAST + 1;

            InputMode s_Mode = InputMode::Game;

            // Keyboard state
            std::array<bool, MAX_KEYS> s_KeyDown{};
            std::array<bool, MAX_KEYS> s_KeyDownLastFrame{};
            std::array<bool, MAX_KEYS> s_KeyConsumed{};

            // Mouse button state
            std::array<bool, MAX_MOUSE_BUTTONS> s_MouseDown{};
            std::array<bool, MAX_MOUSE_BUTTONS> s_MouseDownLastFrame{};
            std::array<bool, MAX_MOUSE_BUTTONS> s_MouseConsumed{};

            // Mouse position & deltas
            double s_MouseX = 0.0;
            double s_MouseY = 0.0;
            double s_LastMouseX = 0.0;
            double s_LastMouseY = 0.0;
            float s_MouseOffsetX = 0.0f;
            float s_MouseOffsetY = 0.0f;
            bool s_FirstMouse = true;

            // Scroll wheel
            float s_ScrollDelta = 0.0f;
            float s_ScrollAccumulator = 0.0f;
        }

        // --- Internal GLFW Callbacks ---
                static void KeyCallback(GLFWwindow*, int key, int, int action, int)
        {
            if (key < GLFW_KEY_SPACE || key >= MAX_KEYS) return;

            if (action == GLFW_PRESS)
            {
                s_KeyDown[key] = true;
            #ifndef NDEBUG
                APEX_INFO("Key Pressed: {} ({})", KeyToString(static_cast<Key>(key)), key);
            #endif
            }
            else if (action == GLFW_RELEASE)
            {
                s_KeyDown[key] = false;
                s_KeyConsumed[key] = false;
            }
        }

        static void MouseButtonCallback(GLFWwindow*, int button, int action, int)
        {
            if (button < 0 || button >= MAX_MOUSE_BUTTONS) return;

            if (action == GLFW_PRESS)
            {
                s_MouseDown[button] = true;
           #ifndef NDEBUG
                APEX_INFO("Mouse Pressed: {}", MouseButtonToString(static_cast<MouseButton>(button)));
            #endif
            }
            else if (action == GLFW_RELEASE)
            {
                s_MouseDown[button] = false;
                s_MouseConsumed[button] = false;
            }
        }


        static void ScrollCallback(GLFWwindow*, double, double yoffset)
        {
            s_ScrollAccumulator += static_cast<float>(yoffset);
        }

        // --- Internal Update Helpers ---
        static void UpdateMouseMovement(GLFWwindow* window)
        {
            glfwGetCursorPos(window, &s_MouseX, &s_MouseY);

            if (s_FirstMouse)
            {
                s_LastMouseX = s_MouseX;
                s_LastMouseY = s_MouseY;
                s_FirstMouse = false;
            }

            s_MouseOffsetX = static_cast<float>(s_MouseX - s_LastMouseX);
            s_MouseOffsetY = static_cast<float>(s_LastMouseY - s_MouseY);
            s_LastMouseX = s_MouseX;
            s_LastMouseY = s_MouseY;

            s_ScrollDelta = s_ScrollAccumulator;
            s_ScrollAccumulator = 0.0f;
        }

        // --- Lifecycle ---
        void Init()
        {
            GLFWwindow* window = Window::GetNativeWindow();
            if (!window)
            {
                APEX_ERROR("Input::Init() failed: Native window is null!");
                return;
            }

            ResetState();
            glfwSetKeyCallback(window, KeyCallback);
            glfwSetMouseButtonCallback(window, MouseButtonCallback);
            glfwSetScrollCallback(window, ScrollCallback);
            APEX_INFO("Input system initialized");
        }

        void ResetState()                       //zero out array
        {
            s_KeyDown.fill(false);
            s_KeyDownLastFrame.fill(false);
            s_KeyConsumed.fill(false);

            s_MouseDown.fill(false);
            s_MouseDownLastFrame.fill(false);
            s_MouseConsumed.fill(false);

            s_MouseOffsetX = 0.0f;
            s_MouseOffsetY = 0.0f;
            s_ScrollDelta = 0.0f;
            s_ScrollAccumulator = 0.0f;
            s_FirstMouse = true;
        }


        void Update()
        {
            GLFWwindow* window = Window::GetNativeWindow();
            if (!window) return;

            // Snapshot previous frame's states BEFORE Window::PollEvents() updates current states!
            s_KeyDownLastFrame = s_KeyDown;
            s_MouseDownLastFrame = s_MouseDown;

            UpdateMouseMovement(window);
        }

        // --- Mode & Consumption ---
        void SetMode(InputMode mode) { s_Mode = mode; }
        InputMode GetMode()          { return s_Mode; }

        void ConsumeKey(Key key)
        {
            const int code = static_cast<int>(key);
            if (code >= 0 && code < MAX_KEYS)
                s_KeyConsumed[code] = true;
        }

        void ConsumeMouseButton(MouseButton button)
        {
            const int code = static_cast<int>(button);
            if (code >= 0 && code < MAX_MOUSE_BUTTONS)
                s_MouseConsumed[code] = true;
        }

        // --- Keyboard Queries ---
        bool IsKeyDown(Key key)
        {
            const int code = static_cast<int>(key);
            if (code < 0 || code >= MAX_KEYS || s_KeyConsumed[code]) return false;
            return s_KeyDown[code];
        }

        bool IsKeyPressed(Key key)
        {
            const int code = static_cast<int>(key);
            if (code < 0 || code >= MAX_KEYS || s_KeyConsumed[code]) return false;
            return s_KeyDown[code] && !s_KeyDownLastFrame[code];
        }

        bool IsKeyReleased(Key key)
        {
            const int code = static_cast<int>(key);
            if (code < 0 || code >= MAX_KEYS) return false;
            return !s_KeyDown[code] && s_KeyDownLastFrame[code];
        }

        // --- Mouse Button Queries ---
        bool IsMouseDown(MouseButton button)
        {
            const int code = static_cast<int>(button);
            if (code < 0 || code >= MAX_MOUSE_BUTTONS || s_MouseConsumed[code]) return false;
            return s_MouseDown[code];
        }

        bool IsMousePressed(MouseButton button)
        {
            const int code = static_cast<int>(button);
            if (code < 0 || code >= MAX_MOUSE_BUTTONS || s_MouseConsumed[code]) return false;
            return s_MouseDown[code] && !s_MouseDownLastFrame[code];
        }

        bool IsMouseReleased(MouseButton button)
        {
            const int code = static_cast<int>(button);
            if (code < 0 || code >= MAX_MOUSE_BUTTONS) return false;
            return !s_MouseDown[code] && s_MouseDownLastFrame[code];
        }

        bool LeftMouseDown()      { return IsMouseDown(MouseButton::Left); }
        bool RightMouseDown()     { return IsMouseDown(MouseButton::Right); }
        bool MiddleMouseDown()    { return IsMouseDown(MouseButton::Middle); }
        bool LeftMousePressed()   { return IsMousePressed(MouseButton::Left); }
        bool RightMousePressed()  { return IsMousePressed(MouseButton::Right); }
        bool MiddleMousePressed() { return IsMousePressed(MouseButton::Middle); }

        // --- Mouse Position & Scroll ---
        float GetMouseX()           { return static_cast<float>(s_MouseX); }
        float GetMouseY()           { return static_cast<float>(s_MouseY); }
        float GetMouseOffsetX()     { return s_MouseOffsetX; }
        float GetMouseOffsetY()     { return s_MouseOffsetY; }
        float GetMouseWheelOffset() { return s_ScrollDelta; }
        bool MouseWheelUp()         { return s_ScrollDelta > 0.0f; }
        bool MouseWheelDown()       { return s_ScrollDelta < 0.0f; }

        // --- Cursor Controls ---
        void DisableCursor() { Window::SetCursorMode(CursorMode::Disabled); s_FirstMouse = true; }
        void HideCursor()    { Window::SetCursorMode(CursorMode::Hidden); }
        void ShowCursor()    { Window::SetCursorMode(CursorMode::Normal); s_FirstMouse = true; }

        void SetCursorPosition(double x, double y)
        {
            if (GLFWwindow* window = Window::GetNativeWindow())
            {
                glfwSetCursorPos(window, x, y);
                s_MouseX = s_LastMouseX = x;
                s_MouseY = s_LastMouseY = y;
            }
        }

        void CenterMouseCursor()
        {
            SetCursorPosition(Window::GetWindowWidth() * 0.5, Window::GetWindowHeight() * 0.5);
        }
    }
}