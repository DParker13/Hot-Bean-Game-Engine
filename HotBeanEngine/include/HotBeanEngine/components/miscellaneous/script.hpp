/**
 * @file script.hpp
 * @author Daniel Parker (DParker13)
 * @brief Component that attaches a native (compiled C++) script to an entity.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <HotBeanEngine/core/all_core.hpp>
#include <HotBeanEngine/editor/iproperty_renderable.hpp>

namespace HBE::Components {
    /**
     * @brief Attaches a native script to an entity.
     *
     * Stores the name of a script registered by the loaded game module.
     * The ScriptSystem instantiates the script and forwards game loop hooks to it.
     */
    struct Script : public Core::IComponent, public Editor::IPropertyRenderable {
        std::string m_script_name = "";

        DEFINE_NAME("Script");
        Script() = default;

        void Serialize(Core::ISerializationWriter &out) const override;
        void Deserialize(Core::ISerializationReader &in) override;
        void RenderProperties(int &id) override;
    };
} // namespace HBE::Components
