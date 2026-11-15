/**
 * @file system_manager.cpp
 * @author Daniel Parker (DParker13)
 * @brief Manages component-system relationship.
 * @version 0.1
 * @date 2025-02-23
 *
 * @copyright Copyright (c) 2025
 */

#include <HotBeanEngine/application/managers/system_manager.hpp>

namespace HBE::Application::Managers {
    using namespace Core;

    SystemManager::~SystemManager() {
        for (auto &[name, system] : m_systems) {
            delete system;
            system = nullptr;
        }
    }

    /**
     * Erases a destroyed entity from all system lists.
     *
     * @param entity The ID of the entity that was destroyed.
     */
    void SystemManager::EntityDestroyed(EntityID entity) {
        int erased_entities = 0;

        LOG_CORE(LoggingType::DEBUG, "Destroying EntityID \"" + std::to_string(entity) + "\"");

        // Erase a destroyed entity from all system lists
        // m_entities is a set so no check needed
        for (auto &[type_name, system] : m_systems) {
            erased_entities += static_cast<int>(system->m_entities.erase(entity));
        }

        LOG_CORE(LoggingType::DEBUG, "Erased EntityID \"" + std::to_string(entity) + "\" from " +
                                         std::to_string(erased_entities) + " Systems");
    }

    /**
     * Notifies each system that an entity's signature has changed.
     *
     * @param entity The ID of the entity whose signature has changed.
     * @param entity_signature The new signature of the entity.
     *
     * This function iterates over each system and checks if the entity's new signature matches the system's signature.
     * If it does, the entity is added to the system's set of entities. If it does not, the entity is removed from the
     * system's set of entities.
     */
    void SystemManager::EntitySignatureChanged(EntityID entity, Signature entity_signature) {
        int entity_added_to_systems = 0;
        int entity_removed_from_systems = 0;

        // Notify each system that an entity's signature changed
        for (auto &[type_name, system] : m_systems) {
            auto const &system_signature = m_signatures[type_name];

            // EntityID signature matches system signature - insert into set
            if ((entity_signature & system_signature) == system_signature) {
                if (system->m_entities.insert(entity).second) {
                    system->OnEntityAdded(entity);
                    entity_added_to_systems++;
                }
            }
            // EntityID signature does not match system signature - erase from set
            else if (system->m_entities.count(entity) > 0) {
                system->OnEntityRemoved(entity);
                system->m_entities.erase(entity);
                entity_removed_from_systems++;
            }
        }

        if (entity_added_to_systems > 0) {
            LOG_CORE(LoggingType::DEBUG, "Added EntityID \"" + std::to_string(entity) + "\" to " +
                                             std::to_string(entity_added_to_systems) + " Systems");
        }

        if (entity_removed_from_systems > 0) {
            LOG_CORE(LoggingType::DEBUG, "Removed EntityID \"" + std::to_string(entity) + "\" from " +
                                             std::to_string(entity_removed_from_systems) + " Systems");
        }
    }

    /**
     * @brief Iterates all systems and calls specific game loop method
     *
     * @param state Current game loop state
     */
    void SystemManager::IterateSystems(GameLoopState state) {
        for (auto &system : m_systems_ordered) {
            switch (state) {
            case GameLoopState::OnStart:
                system->OnStart();
                break;
            case GameLoopState::OnInit:
                system->OnInit();
                break;
            case GameLoopState::OnPreEvent:
                system->OnPreEvent();
                break;
            case GameLoopState::OnFixedUpdate:
                system->OnFixedUpdate();
                break;
            case GameLoopState::OnUpdate:
                system->OnUpdate();
                break;
            case GameLoopState::OnRender:
                system->OnRender();
                break;
            case GameLoopState::OnPostRender:
                system->OnPostRender();
                break;
            default:
                break;
            }
        }
    }

    void SystemManager::IterateSystems(SDL_Event &event, GameLoopState state) {

        if (m_logging_manager->GetLoggingLevel() == LoggingType::DEBUG) {
            switch (state) {
            case GameLoopState::OnWindowResize:
                LOG_CORE(LoggingType::DEBUG, "OnWindowResize called");
                break;
            default:
                break;
            }
        }

        for (auto &system : m_systems_ordered) {
            switch (state) {
            case GameLoopState::OnEvent:
                system->OnEvent(event);
                break;
            case GameLoopState::OnWindowResize:
                system->OnWindowResize(event);
                break;
            default:
                break;
            }
        }

        if (m_logging_manager->GetLoggingLevel() == LoggingType::DEBUG) {
            switch (state) {
            case GameLoopState::OnWindowResize:
                LOG_CORE(LoggingType::DEBUG, "OnWindowResize finished");
                break;
            default:
                break;
            }
        }
    }

    void SystemManager::UnregisterSystem(SystemBase *system) {
        if (!system) {
            return;
        }

        if (!IsSystemRegistered(system)) {
            LOG_CORE(LoggingType::WARNING, "System is not registered");
            return;
        }

        LOG_CORE(LoggingType::DEBUG, "Unregistering System \"" + std::string(system->GetName()) + "\"");
        RemoveSignature(system);
        m_systems_ordered.erase(
            std::remove(m_systems_ordered.begin(), m_systems_ordered.end(), m_systems[std::string(system->GetName())]),
            m_systems_ordered.end());
        m_systems.erase(std::string(system->GetName()));
    }

    bool SystemManager::IsSystemRegistered(SystemBase *system) {
        if (!system) {
            return false;
        }

        return m_systems.find(std::string(system->GetName())) != m_systems.end();
    }

    void SystemManager::RemoveSignature(SystemBase *system) {
        if (!system) {
            return;
        }

        if (!IsSystemRegistered(system)) {
            LOG_CORE(LoggingType::WARNING, "System is not registered");
            return;
        }

        LOG_CORE(LoggingType::DEBUG, "System \"" + std::string(system->GetName()) + "\" Signature removed");

        m_signatures.erase(std::string(system->GetName()));
    }

    std::vector<SystemBase *> SystemManager::GetAllSystems() { return m_systems_ordered; }

    std::string_view SystemManager::GetSystemName(SystemBase *system) const {
        if (!system) {
            return "System Doesn't Exist";
        }

        return system->GetName();
    }

    void SystemManager::SetSignature(SystemBase *system, Signature signature) {
        if (!system) {
            LOG_CORE(LoggingType::WARNING, "System pointer is null");
            return;
        }

        if (!IsSystemRegistered(system)) {
            LOG_CORE(LoggingType::WARNING, "System is not registered");
            return;
        }

        std::string system_name = std::string(system->GetName());

        LOG_CORE(LoggingType::DEBUG, "System \"" + system_name +
                                         "\" Signature set to"
                                         " \"" +
                                         signature.to_string() + "\"");

        // Set the signature for this system
        m_signatures.insert({system_name, signature});
    }

    Signature &SystemManager::GetSignature(SystemBase *system) {
        assert(system != nullptr && "System pointer is null");
        assert(IsSystemRegistered(system) && "System is not registered");

        // Get the signature for this system
        return m_signatures[std::string(system->GetName())];
    }
} // namespace HBE::Application::Managers