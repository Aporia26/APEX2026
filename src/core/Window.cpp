#include <glad/glad.h>

#include "Window.hpp"
#include "debug/Log.hpp"

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    extern "C" {
        __declspec(dllexport) unsigned long NvOptimusEnablement = 0x00000001;
        __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
    }
#endif

namespace APEX
{
    namespace Window
    {
        namespace
        {
            GLFWwindow* s_Window = nullptr;
            WindowConfig s_Config;

            // Framebuffer dimensions (pixels)
            int s_FramebufferWidth = 1280;
            int s_FramebufferHeight = 720;

            // Logical window dimensions (screen coordinates)
            int s_WindowWidth = 1280;
            int s_WindowHeight = 720;

            // Saved windowed state for clean fullscreen restore
            int s_SavedPosX = 100;
            int s_SavedPosY = 100;
            int s_SavedWidth = 1280;
            int s_SavedHeight = 720;

            bool s_IsMinimized = false;
            bool s_IsFocused = true;
            bool s_ForceClosed = false;
        }

        // --- Internal GLFW Callbacks ---
        static void FramebufferSizeCallback(GLFWwindow*, int width, int height)
        {
            s_FramebufferWidth = width;
            s_FramebufferHeight = height;
            s_IsMinimized = (width == 0 || height == 0);

            if (!s_IsMinimized)
            {
                glViewport(0, 0, width, height);
            }
            APEX_INFO("Framebuffer resized: {}x{}", width, height);
        }

        static void WindowSizeCallback(GLFWwindow*, int width, int height)
        {
            s_WindowWidth = width;
            s_WindowHeight = height;
        }

        static void WindowFocusCallback(GLFWwindow*, int focused)
        {
            s_IsFocused = (focused == GLFW_TRUE);
            APEX_INFO("Window focus: {}", s_IsFocused ? "Gained" : "Lost");
        }
        
         // --- Private Helper Functions (One Job Each) ---
        static void ApplyWindowHints(const WindowConfig& config)
        {
        #ifdef __APPLE__
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
        #else
            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        #endif
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
            glfwWindowHint(GLFW_RESIZABLE, config.Resizable ? GLFW_TRUE : GLFW_FALSE);

            if (config.MSAASamples > 0)
                glfwWindowHint(GLFW_SAMPLES, config.MSAASamples);

        #ifdef _DEBUG
            glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
        #endif
        }

        static bool CreateNativeWindow(const WindowConfig& config)
        {
            GLFWmonitor* monitor = nullptr;
            int width = config.Width;
            int height = config.Height;

            if (config.Fullscreen)
            {
                monitor = glfwGetPrimaryMonitor();
                if (const GLFWvidmode* mode = glfwGetVideoMode(monitor))
                {
                    glfwWindowHint(GLFW_RED_BITS, mode->redBits);
                    glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
                    glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
                    glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);
                    width = mode->width;
                    height = mode->height;
                }
            }

            s_Window = glfwCreateWindow(width, height, config.Title.c_str(), monitor, nullptr);
            if (!s_Window)
            {
                APEX_CRITICAL("GLFW window creation failed!");
                return false;
            }

            if (!config.Fullscreen)
                glfwGetWindowPos(s_Window, &s_SavedPosX, &s_SavedPosY);

            return true;
        }

        static bool InitOpenGLContext(const WindowConfig& config)
        {
            glfwMakeContextCurrent(s_Window);

            if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
            {
                APEX_CRITICAL("GLAD initialization failed!");
                return false;
            }

            if (config.MSAASamples > 0)
                glEnable(GL_MULTISAMPLE);

            glfwGetFramebufferSize(s_Window, &s_FramebufferWidth, &s_FramebufferHeight);
            glViewport(0, 0, s_FramebufferWidth, s_FramebufferHeight);
            SetVSync(config.VSync);

            return true;
        }

        static void RegisterCallbacks()
        {
            glfwSetFramebufferSizeCallback(s_Window, FramebufferSizeCallback);
            glfwSetWindowSizeCallback(s_Window, WindowSizeCallback);
            glfwSetWindowFocusCallback(s_Window, WindowFocusCallback);
        }

           // --- Lifecycle ---
        bool Init(const WindowConfig& config)
        {
            s_Config = config;
            s_WindowWidth = s_SavedWidth = config.Width;
            s_WindowHeight = s_SavedHeight = config.Height;

            glfwSetErrorCallback([](int error, const char* description) {
                APEX_ERROR("GLFW Error ({}): {}", error, description);
            });

            if (!glfwInit())
            {
                APEX_CRITICAL("GLFW initialization failed!");
                return false;
            }

            ApplyWindowHints(config);

            if (!CreateNativeWindow(config) || !InitOpenGLContext(config))
            {
                Shutdown();
                return false;
            }

            RegisterCallbacks();

            APEX_INFO("Window initialized: '{}' ({}x{})", s_Config.Title, s_FramebufferWidth, s_FramebufferHeight);
            return true;
        }

        void PollEvents()
        {
            glfwPollEvents();
        }

        void SwapBuffers()
        {
            if (s_Window)
            {
                glfwSwapBuffers(s_Window);
            }
        }

        void Shutdown()
        {
            if (s_Window)
            {
                APEX_INFO("Destroying window '{}'", s_Config.Title);
                glfwDestroyWindow(s_Window);
                s_Window = nullptr;
            }
            glfwTerminate();
            APEX_INFO("GLFW shutdown & clean");
        }

        // --- Queries ---
        bool ShouldClose()      { return !s_Window || s_ForceClosed || glfwWindowShouldClose(s_Window); }
        bool IsMinimized()      { return s_IsMinimized; }
        bool IsFullscreen()     { return s_Config.Fullscreen; }
        bool IsVSync()          { return s_Config.VSync; }
        bool IsFocused()        { return s_IsFocused; }

        int GetWidth()          { return s_FramebufferWidth; }
        int GetHeight()         { return s_FramebufferHeight; }
        int GetWindowWidth()    { return s_WindowWidth; }
        int GetWindowHeight()   { return s_WindowHeight; }
        float GetAspectRatio()  { return s_FramebufferHeight > 0 ? static_cast<float>(s_FramebufferWidth) / static_cast<float>(s_FramebufferHeight) : 1.0f; }

        // --- Controls ---
        void SetTitle(const std::string& title)
        {
            s_Config.Title = title;
            if (s_Window)
            {
                glfwSetWindowTitle(s_Window, s_Config.Title.c_str());
            }
        }

        void SetSize(int width, int height)
        {
            if (s_Window && !s_Config.Fullscreen && width > 0 && height > 0)
            {
                glfwSetWindowSize(s_Window, width, height);
            }
        }

        void SetVSync(bool enabled)
        {
            s_Config.VSync = enabled;
            if (s_Window)
            {
                glfwSwapInterval(enabled ? 1 : 0);
                APEX_INFO("VSync: {}", enabled ? "ON" : "OFF");
            }
        }

        void SetFullscreen(bool fullscreen)
        {
            if (!s_Window || s_Config.Fullscreen == fullscreen) return;

            s_Config.Fullscreen = fullscreen;

            if (s_Config.Fullscreen)
            {
                glfwGetWindowPos(s_Window, &s_SavedPosX, &s_SavedPosY);
                glfwGetWindowSize(s_Window, &s_SavedWidth, &s_SavedHeight);

                GLFWmonitor* monitor = glfwGetPrimaryMonitor();
                const GLFWvidmode* mode = glfwGetVideoMode(monitor);
                if (mode)
                {
                    glfwSetWindowMonitor(s_Window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
                    APEX_INFO("Entered Fullscreen ({}x{} @ {}Hz)", mode->width, mode->height, mode->refreshRate);
                }
            }
            else
            {
                glfwSetWindowMonitor(s_Window, nullptr, s_SavedPosX, s_SavedPosY, s_SavedWidth, s_SavedHeight, 0);
                APEX_INFO("Restored Windowed Mode ({}x{})", s_SavedWidth, s_SavedHeight);
            }
        }

        void ToggleFullscreen()
        {
            SetFullscreen(!s_Config.Fullscreen);
        }

        void Maximize()
        {
            if (s_Window && !s_Config.Fullscreen)
            {
                glfwMaximizeWindow(s_Window);
            }
        }

        void Restore()
        {
            if (s_Window)
            {
                glfwRestoreWindow(s_Window);
            }
        }

        void SetCursorMode(CursorMode mode)
        {
            if (!s_Window) return;

            int glfwMode = GLFW_CURSOR_NORMAL;
            switch (mode)
            {
                case CursorMode::Normal:   glfwMode = GLFW_CURSOR_NORMAL;   break;
                case CursorMode::Hidden:   glfwMode = GLFW_CURSOR_HIDDEN;   break;
                case CursorMode::Disabled: glfwMode = GLFW_CURSOR_DISABLED; break;
            }
            glfwSetInputMode(s_Window, GLFW_CURSOR, glfwMode);
        }

        void ForceClose()
        {
            s_ForceClosed = true;
            if (s_Window)
            {
            APEX_WARN("Window force-close triggered!");
            glfwSetWindowShouldClose(s_Window, GLFW_TRUE);
            }
        }

        GLFWwindow* GetNativeWindow()
        {
        return s_Window;
        }
    }
}