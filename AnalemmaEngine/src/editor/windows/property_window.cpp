/**
 * @file property_window.cpp
 * @author Daniel Parker (DParker13)
 * @brief Implementation of the property window for editing entity properties.
 * Displays and manages component properties with collapsible sections.
 * @version 0.1
 * @date 2025-10-30
 *
 * @copyright Copyright (c) 2025
 */

#include "property_window.hpp"

namespace AE::Editor {
    /// @brief Render the property window, displaying component and custom properties for the selected entity.
    /// @details If an entity is selected, its components are rendered using the appropriate component renderers.
    ///          Custom properties set via SetProperties are also rendered with collapsible headers.
    void PropertyWindow::RenderWindow() {
        if (ImGui::Begin(m_name.c_str(), &m_open)) {
            int id = 0;
            if (m_selected_entity) {
                // Render all components for the selected entity
                for (auto *component : g_ecs.GetAllComponents(*m_selected_entity)) {
                    const auto *renderer = m_component_renderers.Find(*component);
                    if (renderer &&
                        ImGui::CollapsingHeader(component->GetName().data(), ImGuiTreeNodeFlags_DefaultOpen)) {
                        (*renderer)(*component, id);
                    }
                }
            }

            // Render all custom properties for the selected entity
            for (auto &property : m_properties) {
                if (ImGui::CollapsingHeader(property.first.data(), ImGuiTreeNodeFlags_DefaultOpen)) {
                    property.second->RenderProperties(id);
                }
            }
        }
        ImGui::End();
    }
} // namespace AE::Editor