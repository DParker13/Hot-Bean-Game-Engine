/**
 * @file scalar.hpp
 * @author Daniel Parker (DParker13)
 * @brief Scalar property node.
 * @version 0.1
 * @date 2026-12-13
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <imgui.h>

#include <string_view>

namespace AE::Editor::PropertyNodes {
    template <typename T>
    struct Scalar {
        static bool RenderProperty(int &id, std::string_view label, ImGuiDataType type, T &value, T min, T max,
                                   bool disabled = false) {
            ImGui::PushID(id++);
            ImGui::Text("%s", label.data());
            ImGui::SameLine();
            ImGui::PushItemWidth(50.0f);
            ImGui::BeginDisabled(disabled);
            bool changed = ImGui::DragScalar("", type, &value, 1.0f, &min, &max);
            ImGui::EndDisabled();
            ImGui::PopItemWidth();
            ImGui::PopID();
            return changed;
        }
    };
} // namespace AE::Editor::PropertyNodes
