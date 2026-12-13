/**
 * @file collider_2d.cpp
 * @author Daniel Parker (DParker13)
 * @brief Used for 2D collision detection.
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/physics/collider_2d.hpp>

namespace AE::Components {
    void Collider2D::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Collider2D");
        out.Write("bounding_box", m_size);
        out.Write("is_trigger", m_is_trigger);
        out.EndSection();
    }

    void Collider2D::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Collider2D");
        in.Read("bounding_box", m_size);
        in.Read("is_trigger", m_is_trigger);
        in.EndSection();
    }

} // namespace AE::Components