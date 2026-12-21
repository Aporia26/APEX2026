#include <glad/glad.h>

#include "Engine.hpp"
#include "../core/Window.hpp"
#include "../core/Input.hpp"

#include "../core/pch.h"
#include "../core/debug/Log.hpp"

namespace APEX
{
    namespace Engine
    {
        void Run()
        {
            Log::Init();

            WindowConfig config;
            config.Title = "~ APEX ENGINE ~";
            config.Width = 1280;
            config.Height = 720;
            config.Fullscreen = false;
            config.VSync = true;

            if (!Window::Init(config))
            {
                Log::Shutdown();
                return;
            }

            Input::Init();
            Log::LogSystemInfo();

            while (!Window::ShouldClose())
            {
                Input::Update();      // 1. Save last frame's key/mouse states
                Window::PollEvents(); // 2. Process OS events -> updates s_KeyDown via callbacks

                // Input & Game Logic 
                if (Input::IsKeyPressed(Key::F11))
                    Window::ToggleFullscreen();

                if (Input::IsKeyPressed(Key::Escape))
                Window::ForceClose();

                

                if (!Window::IsMinimized())
                {
                    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
                    glClear(GL_COLOR_BUFFER_BIT);
                }

                Window::SwapBuffers();
            }

            Window::Shutdown();
            Log::Shutdown();
        }
    }
}