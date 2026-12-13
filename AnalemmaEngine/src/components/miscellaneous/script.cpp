/**
 * @file script.cpp
 * @author Daniel Parker (DParker13)
 * @brief Component that attaches a native (compiled C++) script to an entity.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/miscellaneous/script.hpp>

namespace AE::Components {
    void Script::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Script");
        out.Write("script", m_script_name);
        out.EndSection();
    }

    void Script::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Script");
        in.Read("script", m_script_name);
        in.EndSection();
    }

} // namespace AE::Components
