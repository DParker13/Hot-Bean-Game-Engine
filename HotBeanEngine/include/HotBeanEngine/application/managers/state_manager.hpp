/**
 * @file application_state_manager.hpp
 * @author Daniel Parker (DParker13)
 * @brief Manages application state transitions and control.
 * @version 0.1
 * @date 2025-12-09
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

namespace HBE {
    namespace Application {
        class Application;
    }
} // namespace HBE

namespace HBE::Application::Managers {
    /**
     * @brief Enum representing the state of the application.
     */
    enum class ApplicationState {
        Stopped, /// The application is stopped.
        Playing, /// The application is playing.
        Paused   /// The application is paused.
    };

    /// @brief Manages the state of the application, including transitions between Stopped, Playing, and Paused states.
    class StateManager {
    private:
        ApplicationState m_state = ApplicationState::Stopped;
        ApplicationState m_previous_state = ApplicationState::Stopped;
        ApplicationState m_queued_state = ApplicationState::Stopped;

    public:
        StateManager() = default;
        ~StateManager() = default;

        /// @brief Queues a state change for the application.
        /// @param new_state The new application state to transition to.
        void QueueStateChange(ApplicationState new_state) { m_queued_state = new_state; }

        /// @brief Gets the current application state.
        /// @return The current ApplicationState.
        ApplicationState GetState() const { return m_state; }

        /// @brief Gets the previous application state.
        /// @return The previous ApplicationState.
        ApplicationState GetPreviousState() const { return m_previous_state; }

        /// @brief Checks if the application is currently in the specified state.
        /// @param state The state to check against.
        /// @return true if the application is in the specified state, false otherwise.
        bool IsState(ApplicationState state) const { return m_state == state; }

    private:
        friend class HBE::Application::Application;

        void UpdateGameLoopState();
    };
} // namespace HBE::Application::Managers
