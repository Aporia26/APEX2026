#pragma once

#include "pch.h"
#include <GLFW/glfw3.h>

namespace APEX
{
    enum class CursorMode
    {
        Normal,   // Visible, free movement (Editor)
        Hidden,   // Invisible when over window
        Disabled  // Locked & hidden (FPS Camera)
    };

    struct WindowConfig
    {
        std::string Title = "~ APEX ENGINE ~";
        int Width = 1280;
        int Height = 720;
        bool Fullscreen = false;
        bool VSync = true;
        bool Resizable = true;
        int MSAASamples = 4; 
    };

    namespace Window
    {
        // Lifecycle
        bool Init(const WindowConfig& config = WindowConfig{});
        void PollEvents();
        void SwapBuffers();
        void Shutdown();

        // State Queries
        bool ShouldClose();
        bool IsMinimized();
        bool IsFullscreen();
        bool IsVSync();
        bool IsFocused();

        // Dimensions (Framebuffer = actual pixels for OpenGL; Window = logical coords for Mouse)
        int GetWidth();
        int GetHeight();
        int GetWindowWidth();
        int GetWindowHeight();
        float GetAspectRatio();

        // Window Controls
        void SetTitle(const std::string& title);
        void SetSize(int width, int height);
        void SetVSync(bool enabled);
        void SetFullscreen(bool fullscreen);
        void ToggleFullscreen();
        void Maximize();
        void Restore();
        void SetCursorMode(CursorMode mode);
        void ForceClose();

        // Native Handle 
        GLFWwindow* GetNativeWindow();
    }
}

