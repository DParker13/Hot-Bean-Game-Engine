/**
 * @file script.cpp
 * @author Daniel Parker (DParker13)
 * @brief Component that attaches a native (compiled C++) script to an entity.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#include <HotBeanEngine/components/miscellaneous/script.hpp>

#include <HotBeanEngine/editor/property_nodes/string.hpp>

namespace HBE::Components {
    using namespace Editor::PropertyNodes;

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

    void Script::RenderProperties(int &id) { String::RenderProperty(id, "ScriptBase", m_script_name, true); }
} // namespace HBE::Components
