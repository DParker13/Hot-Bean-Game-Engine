/**
 * @file property_window.hpp
 * @author Daniel Parker (DParker13)
 * @brief Window for editing entity component properties.
 * @version 0.1
 * @date 2025-10-30
 *
 * @copyright Copyright (c) 2025
 */
#pragma once

#include <imgui.h>
#include <optional>

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/editor/iproperty_renderable.hpp>
#include <AnalemmaEngine/editor/window_base.hpp>

#include "../component_property_renderers.hpp"

namespace AE::Editor {
    /**
     * @class PropertyWindow
     * @brief Window for editing entity component properties.
     *
     * Displays and manages component properties with collapsible sections.
     * Allows users to inspect and modify properties of selected entities.
     */
    class PropertyWindow : public WindowBase {
    private:
        std::vector<std::pair<std::string, IPropertyRenderable *>> m_properties;
        ComponentPropertyRenderers m_component_renderers;
        std::optional<Core::EntityID> m_selected_entity;

    public:
        PropertyWindow() : WindowBase("Properties") {}
        ~PropertyWindow() = default;

        void RenderWindow() override;

        /// @brief Set the custom properties for the property window.
        /// @param properties A vector of property names and their corresponding renderable objects.
        void SetProperties(std::vector<std::pair<std::string, IPropertyRenderable *>> properties) {
            m_selected_entity.reset();
            m_properties = std::move(properties);
        }

        /// @brief Set the selected entity for the property window.
        /// @param entity The ID of the entity to select.
        void SetSelectedEntity(Core::EntityID entity) {
            m_properties.clear();
            m_selected_entity = entity;
        }
    };
} // namespace AE::Editor