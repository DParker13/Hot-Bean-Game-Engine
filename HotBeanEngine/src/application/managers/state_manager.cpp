/**
 * @file state_manager.cpp
 * @author Daniel Parker (DParker13)
 * @brief Implementation of application state control.
 * @version 0.1
 * @date 2025-12-09
 *
 * @copyright Copyright (c) 2025
 */

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/application/managers/state_manager.hpp>

namespace HBE::Application::Managers {

    /// @brief Updates the game loop state based on the queued state change. Handles necessary transitions and logs
    /// state changes.
    void StateManager::UpdateGameLoopState() {
        m_previous_state = m_state;
        m_state = m_queued_state;

        // Log state transition
        if (m_previous_state != m_state) {
            std::string previous_state_str = (m_previous_state == ApplicationState::Stopped)   ? "Stopped"
                                             : (m_previous_state == ApplicationState::Playing) ? "Playing"
                                                                                               : "Paused";
            std::string new_state_str = (m_state == ApplicationState::Stopped)   ? "Stopped"
                                        : (m_state == ApplicationState::Playing) ? "Playing"
                                                                                 : "Paused";

            LOG(LoggingType::Info, "Game state transition: " + previous_state_str + " -> " + new_state_str);
        }
    }

} // namespace HBE::Application::Managers
