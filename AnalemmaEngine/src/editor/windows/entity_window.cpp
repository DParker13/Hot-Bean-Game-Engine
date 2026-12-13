/**
 * @file entity_window.cpp
 * @author Daniel Parker (DParker13)
 * @brief Implementation of the entity window for browsing and selecting entities.
 * Displays entities organized by their systems and allows component property editing.
 * @version 0.1
 * @date 2025-10-30
 *
 * @copyright Copyright (c) 2025
 */

#include "entity_window.hpp"

namespace AE::Editor {
    using namespace Core;

    void EntityWindow::RenderWindow() {
        if (ImGui::Begin(m_name.c_str(), &m_open)) {
            int id = 0;
            for (auto &system : g_ecs.GetAllSystems()) {
                ImGui::BeginGroup();
                if (ImGui::CollapsingHeader(system->GetName().data(), ImGuiTreeNodeFlags_Framed)) {
                    for (auto &entity : system->m_entities) {
                        std::string entity_label = "Entity " + std::to_string(entity);
                        ImGui::PushID(id); // Ensure unique ID for each entity menu item

                        if (ImGui::MenuItem(entity_label.c_str())) {
                            EntitySelected(entity);
                        }

                        ImGui::PopID();
                        id++;
                    }
                }
                ImGui::EndGroup();
            }
        }
        ImGui::End();
    }

    void EntityWindow::EntitySelected(EntityID entity) {
        if (m_property_window) {
            m_property_window->SetSelectedEntity(entity);
        }
        else {
            LOG(LoggingType::Error, "Property window was never setup.");
        }
    }
} // namespace AE::Editor