/**
 * @file name.hpp
 * @author Daniel Parker (DParker13)
 * @brief Name component for identifying entities
 * @version 0.1
 * @date 2025-12-19
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <AnalemmaEngine/core/all_core.hpp>
#include <AnalemmaEngine/editor/iproperty_renderable.hpp>

namespace AE::Components {
    /**
     * @brief Name component for identifying entities
     * Stores a human-readable name for an entity.
     */
    struct Name : public Core::IComponent, public Editor::IPropertyRenderable {
        std::string m_name = "";

        DEFINE_NAME("Name");
        Name() = default;

        void Serialize(Core::ISerializationWriter &out) const override;
        void Deserialize(Core::ISerializationReader &in) override;
        void RenderProperties(int &id) override;
    };
} // namespace AE::Components