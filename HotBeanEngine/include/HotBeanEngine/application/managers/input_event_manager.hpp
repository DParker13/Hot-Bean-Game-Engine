/**
 * @file input_event_manager.hpp
 * @author Daniel Parker (DParker13)
 * @brief Manager for handling user input events.
 * @version 0.1
 * @date 2025-03-02
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

namespace HBE::Application::Managers {
    /**
     * @brief Manager for handling user input.
     */
    class InputEventManager {
    private:
        std::unordered_set<SDL_Keycode> m_keys_pressed;
        std::unordered_set<Uint8> m_mouse_buttons_pressed;
        glm::vec2 m_mouse_position = {0.0f, 0.0f};
        float m_mouse_wheel_delta = 0.0f;

    public:
        InputEventManager() = default;
        ~InputEventManager() = default;

        void OnEvent(SDL_Event &event);
        void OnUpdate();

        const std::unordered_set<SDL_Keycode> &GetKeysPressed() const { return m_keys_pressed; }
        const std::unordered_set<Uint8> &GetMouseButtonsPressed() const { return m_mouse_buttons_pressed; }
        const glm::vec2 &GetMousePosition() const { return m_mouse_position; }
        float GetMouseWheelDelta() const { return m_mouse_wheel_delta; }

    protected:
        virtual void OnKeyDown(SDL_Event &event) { m_keys_pressed.insert(event.key.key); };
        virtual void OnKeyUp(SDL_Event &event) { m_keys_pressed.erase(event.key.key); };
        virtual void OnMouseButtonDown(SDL_Event &event) { m_mouse_buttons_pressed.insert(event.button.button); };
        virtual void OnMouseButtonUp(SDL_Event &event) { m_mouse_buttons_pressed.erase(event.button.button); };
        virtual void OnMouseMove(SDL_Event &event) { m_mouse_position = {event.motion.x, event.motion.y}; };
        virtual void OnMouseWheel(SDL_Event &event) { m_mouse_wheel_delta = event.wheel.y; };
    };
} // namespace HBE::Application::Managers