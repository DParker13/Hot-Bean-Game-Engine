/**
 * @file collider_2d.hpp
 * @author Daniel Parker (DParker13)
 * @brief Used for 2D collision detection.
 * @version 0.1
 * @date 2025-03-02
 *
 * @copyright Copyright (c) 2025
 */
#pragma once

#include <AnalemmaEngine/core/all_core.hpp>
#include <AnalemmaEngine/editor/iproperty_renderable.hpp>

#include <AnalemmaEngine/editor/property_nodes/bool.hpp>
#include <AnalemmaEngine/editor/property_nodes/enum.hpp>
#include <AnalemmaEngine/editor/property_nodes/vec2.hpp>

namespace AE::Components {

    /**
     * @brief 2D collision shape component
     *
     * Defines collision boundaries for physics bodies.
     * Integrates with Box2D shape system.
     */
    struct Collider2D : public Core::IComponent, public Editor::IPropertyRenderable {
        enum class ColliderShape { Box, Circle };

        ColliderShape m_shape = ColliderShape::Box;
        glm::vec2 m_size = {0.0f, 0.0f};
        bool m_is_trigger = false;

        DEFINE_NAME("Collider2D");
        Collider2D() = default;
        Collider2D(ColliderShape shape) : m_shape(shape) {}

        void Serialize(Core::ISerializationWriter &out) const override;
        void Deserialize(Core::ISerializationReader &in) override;
        void RenderProperties(int &id) override;
    };
} // namespace AE::Components