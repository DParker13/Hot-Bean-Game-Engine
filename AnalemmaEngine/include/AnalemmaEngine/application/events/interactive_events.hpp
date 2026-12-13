/**
 * @file interactive_events.hpp
 * @author Daniel Parker
 * @brief Event structures for user interactions.
 * @version 0.1
 * @date 2026-02-27
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <AnalemmaEngine/core/entity.hpp>

namespace AE::Application::Events {
    using Core::EntityID;

    /// @brief Emitted when the mouse enters an interactive element's bounds.
    struct OnEnterEvent {
        EntityID entity_id;
    };

    /// @brief Emitted when the mouse exits an interactive element's bounds.
    struct OnExitEvent {
        EntityID entity_id;
    };

    /// @brief Emitted when an interactive element is clicked.
    struct OnClickEvent {
        EntityID entity_id;
    };
} // namespace AE::Application::Events
