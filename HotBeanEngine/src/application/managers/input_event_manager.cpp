/**
 * @file input_event_manager.cpp
 * @author Daniel Parker (DParker13)
 * @brief Implementation of the input event listener that handles SDL events.
 * Processes keyboard, mouse, and input state tracking.
 * @version 0.1
 * @date 2026-01-21
 *
 * @copyright Copyright (c) 2025
 */

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/application/managers/input_event_manager.hpp>

namespace HBE::Application::Managers {
    void InputEventManager::OnEvent(SDL_Event &event) {
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.repeat == 0) {
            OnKeyDown(event);
        }
        else if (event.type == SDL_EVENT_KEY_UP) {
            OnKeyUp(event);
        }
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            OnMouseButtonDown(event);
        }
        else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            OnMouseButtonUp(event);
        }
        else if (event.type == SDL_EVENT_MOUSE_MOTION) {
            OnMouseMove(event);
        }
        else if (event.type == SDL_EVENT_MOUSE_WHEEL) {
            OnMouseWheel(event);
        }
    }

    void InputEventManager::OnUpdate() {
        // Reset mouse wheel delta after processing
        m_mouse_wheel_delta = 0.0f;
    }
} // namespace HBE::Application::Managers