/**
 * @file controller.hpp
 * @author Daniel Parker (DParker13)
 * @brief Controller component. Used to control an entity using user input.
 * @version 0.1
 * @date 2025-02-23
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <AnalemmaEngine/core/all_core.hpp>

namespace AE::Components {
    /**
     * @brief Input controller component for player input handling
     *
     * Maps input actions to entity behavior.
     * Supports keyboard, mouse, and gamepad input.
     */
    struct Controller : public Core::IComponent {
        bool controllable = true;

        DEFINE_NAME("Controller");
        Controller() = default;

        void Serialize(Core::ISerializationWriter &out) const override;
        void Deserialize(Core::ISerializationReader &in) override;
    };
} // namespace AE::Components