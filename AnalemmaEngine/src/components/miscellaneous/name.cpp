/**
 * @file name.cpp
 * @author Daniel Parker (DParker13)
 * @brief Name component for identifying entities
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/miscellaneous/name.hpp>

namespace AE::Components {
    void Name::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Name");
        out.Write("name", m_name);
        out.EndSection();
    }

    void Name::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Name");
        in.Read("name", m_name);
        in.EndSection();
    }

} // namespace AE::Components