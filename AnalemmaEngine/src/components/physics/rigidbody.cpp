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

namespace AE::Components {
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

} // namespace AE::Components
