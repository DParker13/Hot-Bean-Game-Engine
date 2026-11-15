/**
 * @file script_system.cpp
 * @author Daniel Parker (DParker13)
 * @brief System that instantiates and drives native scripts attached to entities.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/systems/scripting/script_system.hpp>

namespace HBE::Systems {
    using Core::LoggingType;

    ScriptSystem::ScriptSystem() {
        // Ensure script instances (whose code lives in the game module) are destroyed before the module unloads
        m_pre_unload_callback_id = g_app.GetModuleManager().AddPreUnloadCallback([this]() { DestroyAllScripts(); });
    }

    ScriptSystem::~ScriptSystem() {
        DestroyAllScripts();
        g_app.GetModuleManager().RemovePreUnloadCallback(m_pre_unload_callback_id);
    }

    Core::ScriptBase *ScriptSystem::CreateScriptForEntity(EntityID entity) {
        auto &script_component = g_ecs.GetComponent<Script>(entity);

        if (script_component.m_script_name.empty()) {
            LOG(LoggingType::WARNING, "Script name is empty for entity " + std::to_string(entity));
            return nullptr;
        }

        std::unique_ptr<Core::ScriptBase> script =
            g_app.GetModuleManager().CreateScript(script_component.m_script_name);
        if (!script) {
            LOG(LoggingType::WARNING, "No script registered with name \"" + script_component.m_script_name +
                                          "\" for entity " + std::to_string(entity));
            return nullptr;
        }

        script->m_entity = entity;

        Core::ScriptBase *raw_script = script.get();
        m_scripts[entity] = std::move(script);

        return raw_script;
    }

    // TODO: Iterating m_scripts while a script hook creates/destroys entities with Script components
    // mutates the map mid-loop (via OnEntityAdded/OnEntityRemoved) and invalidates the iterator (UB).
    // Applies to all hook loops below (OnStart/OnUpdate/OnFixedUpdate/OnEvent/DestroyAllScripts).
    // Short-term fix: iterate a snapshot of entity IDs and re-lookup each in m_scripts.
    // Proper fix: defer structural ECS changes to a command queue flushed between systems.
    void ScriptSystem::OnStart() {
        m_started = true;

        for (auto &entity : m_entities) {
            if (m_scripts.find(entity) == m_scripts.end()) {
                CreateScriptForEntity(entity);
            }
        }

        for (auto &[entity, script] : m_scripts) {
            if (script) {
                script->OnStart();
            }
        }
    }

    void ScriptSystem::OnUpdate() {
        for (auto &[entity, script] : m_scripts) {
            if (script) {
                script->OnUpdate();
            }
        }
    }

    void ScriptSystem::OnFixedUpdate() {
        for (auto &[entity, script] : m_scripts) {
            if (script) {
                script->OnFixedUpdate();
            }
        }
    }

    void ScriptSystem::OnEvent(SDL_Event &event) {
        for (auto &[entity, script] : m_scripts) {
            if (script) {
                script->OnEvent(event);
            }
        }
    }

    void ScriptSystem::OnEntityAdded(EntityID entity) {
        if (m_scripts.find(entity) != m_scripts.end()) {
            return;
        }

        Core::ScriptBase *script = CreateScriptForEntity(entity);

        // Entities added after the scene has started get their OnStart immediately
        if (script && m_started) {
            script->OnStart();
        }
    }

    void ScriptSystem::OnEntityRemoved(EntityID entity) {
        auto it = m_scripts.find(entity);
        if (it != m_scripts.end()) {
            if (it->second) {
                it->second->OnDestroy();
            }
            m_scripts.erase(it);
        }
    }

    void ScriptSystem::DestroyAllScripts() {
        for (auto &[entity, script] : m_scripts) {
            if (script) {
                script->OnDestroy();
            }
        }

        m_scripts.clear();
    }
} // namespace HBE::Systems
