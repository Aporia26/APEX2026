#pragma once

#include <cstdint>
#include <string_view>

namespace APEX
{
    enum class Key : uint16_t
    {
        Space         = 32,
        Apostrophe    = 39,  // '
        Comma         = 44,  // ,
        Minus         = 45,  // -
        Period        = 46,  // .
        Slash         = 47,  // /

        D0 = 48, D1 = 49, D2 = 50, D3 = 51, D4 = 52,
        D5 = 53, D6 = 54, D7 = 55, D8 = 56, D9 = 57,

        Semicolon     = 59,  // ;
        Equal         = 61,  // =

        A = 65, B = 66, C = 67, D = 68, E = 69, F = 70, G = 71,
        H = 72, I = 73, J = 74, K = 75, L = 76, M = 77, N = 78,
        O = 79, P = 80, Q = 81, R = 82, S = 83, T = 84, U = 85,
        V = 86, W = 87, X = 88, Y = 89, Z = 90,

        LeftBracket   = 91,  // [
        Backslash     = 92,  /* \ */
        RightBracket  = 93,  // ]
        GraveAccent   = 96,  // `

        // Function & Control Keys
        Escape        = 256,
        Enter         = 257,
        Tab           = 258,
        Backspace     = 259,
        Insert        = 260,
        Delete        = 261,
        Right         = 262,
        Left          = 263,
        Down          = 264,
        Up            = 265,
        PageUp        = 266,
        PageDown      = 267,
        Home          = 268,
        End           = 269,
        CapsLock      = 280,
        ScrollLock    = 281,
        NumLock       = 282,
        PrintScreen   = 283,
        Pause         = 284,

        F1  = 290, F2  = 291, F3  = 292, F4  = 293, F5  = 294, F6  = 295,
        F7  = 296, F8  = 297, F9  = 298, F10 = 299, F11 = 300, F12 = 301,

        // Modifiers
        LeftShift     = 340,
        LeftControl   = 341,
        LeftAlt       = 342,
        LeftSuper     = 343,
        RightShift    = 344,
        RightControl  = 345,
        RightAlt      = 346,
        RightSuper    = 347,
        Menu          = 348
    };

    enum class MouseButton : uint8_t
    {
        Button0 = 0,
        Button1 = 1,
        Button2 = 2,
        Button3 = 3,
        Button4 = 4,
        Button5 = 5,
        Button6 = 6,
        Button7 = 7,

        Left   = Button0,
        Right  = Button1,
        Middle = Button2
    };

    constexpr std::string_view KeyToString(Key key)
    {
        switch (key)
        {
            case Key::Space:        return "Space";
            case Key::Apostrophe:   return "'";
            case Key::Comma:        return ",";
            case Key::Minus:        return "-";
            case Key::Period:       return ".";
            case Key::Slash:        return "/";

            case Key::D0: return "0"; case Key::D1: return "1"; case Key::D2: return "2";
            case Key::D3: return "3"; case Key::D4: return "4"; case Key::D5: return "5";
            case Key::D6: return "6"; case Key::D7: return "7"; case Key::D8: return "8";
            case Key::D9: return "9";

            case Key::Semicolon:    return ";";
            case Key::Equal:        return "=";

            case Key::A: return "A"; case Key::B: return "B"; case Key::C: return "C";
            case Key::D: return "D"; case Key::E: return "E"; case Key::F: return "F";
            case Key::G: return "G"; case Key::H: return "H"; case Key::I: return "I";
            case Key::J: return "J"; case Key::K: return "K"; case Key::L: return "L";
            case Key::M: return "M"; case Key::N: return "N"; case Key::O: return "O";
            case Key::P: return "P"; case Key::Q: return "Q"; case Key::R: return "R";
            case Key::S: return "S"; case Key::T: return "T"; case Key::U: return "U";
            case Key::V: return "V"; case Key::W: return "W"; case Key::X: return "X";
            case Key::Y: return "Y"; case Key::Z: return "Z";

            case Key::LeftBracket:  return "[";
            case Key::Backslash:    return "\\";
            case Key::RightBracket: return "]";
            case Key::GraveAccent:  return "`";

            case Key::Escape:       return "Escape";
            case Key::Enter:        return "Enter";
            case Key::Tab:          return "Tab";
            case Key::Backspace:    return "Backspace";
            case Key::Insert:       return "Insert";
            case Key::Delete:       return "Delete";
            case Key::Right:        return "Right Arrow";
            case Key::Left:         return "Left Arrow";
            case Key::Down:         return "Down Arrow";
            case Key::Up:           return "Up Arrow";
            case Key::PageUp:       return "Page Up";
            case Key::PageDown:     return "Page Down";
            case Key::Home:         return "Home";
            case Key::End:          return "End";
            case Key::CapsLock:     return "Caps Lock";
            case Key::ScrollLock:   return "Scroll Lock";
            case Key::NumLock:      return "Num Lock";
            case Key::PrintScreen:  return "Print Screen";
            case Key::Pause:        return "Pause";

            case Key::F1:  return "F1";  case Key::F2:  return "F2";  case Key::F3:  return "F3";
            case Key::F4:  return "F4";  case Key::F5:  return "F5";  case Key::F6:  return "F6";
            case Key::F7:  return "F7";  case Key::F8:  return "F8";  case Key::F9:  return "F9";
            case Key::F10: return "F10"; case Key::F11: return "F11"; case Key::F12: return "F12";

            case Key::LeftShift:    return "Left Shift";
            case Key::LeftControl:  return "Left Ctrl";
            case Key::LeftAlt:      return "Left Alt";
            case Key::LeftSuper:    return "Left Super";
            case Key::RightShift:   return "Right Shift";
            case Key::RightControl: return "Right Ctrl";
            case Key::RightAlt:     return "Right Alt";
            case Key::RightSuper:   return "Right Super";
            case Key::Menu:         return "Menu";

            default:                return "Unknown Key";
        }
    }

    constexpr std::string_view MouseButtonToString(MouseButton button)
    {
        switch (button)
        {
            case MouseButton::Left:    return "Mouse Left";
            case MouseButton::Right:   return "Mouse Right";
            case MouseButton::Middle:  return "Mouse Middle";
            case MouseButton::Button3: return "Mouse Button 4";
            case MouseButton::Button4: return "Mouse Button 5";
            default:                   return "Mouse Unknown";
        }
    }
}
