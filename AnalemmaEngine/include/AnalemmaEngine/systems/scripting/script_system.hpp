/**
 * @file script_system.hpp
 * @author Daniel Parker (DParker13)
 * @brief System that instantiates and drives native scripts attached to entities.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <memory>
#include <unordered_map>

#include <AnalemmaEngine/components/miscellaneous/script.hpp>
#include <AnalemmaEngine/core/script_base.hpp>
#include <AnalemmaEngine/core/system.hpp>

namespace AE::Systems {
    using Components::Script;
    using Core::EntityID;

    /**
     * @brief Drives native scripts attached to entities via the Script component.
     *
     * Creates one script instance per entity (using the ModuleManager's script registry)
     * and forwards game loop hooks to it. ScriptBase instances are destroyed when the entity
     * is removed or before the game module is unloaded.
     */
    class ScriptSystem : public Core::GameSystemBase<Script> {
    private:
        std::unordered_map<EntityID, std::unique_ptr<Core::ScriptBase>> m_scripts;
        bool m_started = false;
        size_t m_pre_unload_callback_id = 0;

    public:
        DEFINE_NAME("Script System")

        ScriptSystem();
        ~ScriptSystem() override;

        // System interface
        void OnStart() override;
        void OnUpdate() override;
        void OnFixedUpdate() override;
        void OnEvent(SDL_Event &event) override;
        void OnEntityAdded(EntityID entity) override;
        void OnEntityRemoved(EntityID entity) override;

        /// @brief Destroy all script instances. Called before the game module is unloaded.
        void DestroyAllScripts();

    private:
        /// @brief Create (or recreate) the script instance for an entity from its Script component.
        Core::ScriptBase *CreateScriptForEntity(EntityID entity);
    };
} // namespace AE::Systems
