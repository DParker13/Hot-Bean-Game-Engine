/**
 * @file window_base.hpp
 * @author Daniel Parker (DParker13)
 * @brief Interface for GUI windows using ImGui.
 * @version 0.1
 * @date 2025-10-26
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <string>

namespace HBE::Editor {
    class WindowBase {
    public:
        bool m_open;
        bool m_menu_item_visible;
        std::string m_name;

    public:
        WindowBase(std::string name, bool open, bool menu_item_visible)
            : m_name(name), m_open(open), m_menu_item_visible(menu_item_visible) {}
        WindowBase(std::string name, bool open) : WindowBase(name, open, true) {}
        WindowBase(std::string name) : WindowBase(name, true, true) {}
        WindowBase() : WindowBase("Default Window", true, true) {}
        virtual ~WindowBase() = default;

        virtual void RenderWindow() = 0;
    };
} // namespace HBE::Editor