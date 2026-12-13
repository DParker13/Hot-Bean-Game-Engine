/**
 * @file rigidbody.cpp
 * @author Daniel Parker (DParker13)
 * @brief Rigidbody component. Used for 2D physics calculations.
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/physics/rigidbody.hpp>

#include <AnalemmaEngine/editor/property_nodes/enum.hpp>
#include <AnalemmaEngine/editor/property_nodes/float.hpp>
#include <AnalemmaEngine/editor/property_nodes/int.hpp>
#include <AnalemmaEngine/editor/property_nodes/vec2.hpp>

namespace AE::Components {
    using namespace Editor::PropertyNodes;

    void RigidBody::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("RigidBody");
        out.Write("mass", m_mass);
        out.Write("type", (int)m_type);
        out.EndSection();
    }

    void RigidBody::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("RigidBody");
        in.Read("mass", m_mass);
        in.Read("type", (int &)m_type);
        in.EndSection();
    }

    void RigidBody::RenderProperties(int &id) {
        Int::RenderProperty(id, "ID", m_body_id.index1, INT_MIN, INT_MAX, true);
        Float::RenderProperty(id, "Mass", m_mass, 0.0f);
        Enum::RenderProperty<b2BodyType>(id, "Type", m_type,
                                         {{b2BodyType::b2_staticBody, "Static"},
                                          {b2BodyType::b2_kinematicBody, "Kinematic"},
                                          {b2BodyType::b2_dynamicBody, "Dynamic"}});
    }
} // namespace AE::Components
