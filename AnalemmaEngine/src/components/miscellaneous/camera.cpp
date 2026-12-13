/**
 * @file camera.cpp
 * @author Daniel Parker (DParker13)
 * @brief Camera component. Used for rendering a 2D scene.
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/miscellaneous/camera.hpp>

namespace AE::Components {
    void Camera::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Camera");
        if (!m_active) {
            out.Write("active", m_active);
        }
        if (m_zoom != 1.0f) {
            out.Write("zoom", m_zoom);
        }
        if (m_layer_mask.any()) {
            out.Write("layer_mask", m_layer_mask.to_string());
        }
        if (m_viewport_position != glm::vec2{0.0f, 0.0f}) {
            out.Write("viewport_position", m_viewport_position);
        }
        if (m_viewport_size != glm::vec2{1.0f, 1.0f}) {
            out.Write("viewport_size", m_viewport_size);
        }
        out.EndSection();
    }

    void Camera::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Camera");
        in.Read("active", m_active);
        in.Read("zoom", m_zoom);

        std::string layer_mask_str;
        in.Read("layer_mask", layer_mask_str);
        if (!layer_mask_str.empty()) {
            m_layer_mask = string_to_bitset(layer_mask_str);
        }

        in.Read("viewport_position", m_viewport_position);
        in.Read("viewport_size", m_viewport_size);
        in.EndSection();
    }

} // namespace AE::Components