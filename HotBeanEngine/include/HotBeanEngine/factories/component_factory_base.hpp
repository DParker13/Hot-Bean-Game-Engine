/**
 * @file component_factory_base.hpp
 * @author Daniel Parker (DParker13)
 * @brief Component factory interface for creating and registering components.
 * @version 0.1
 * @date 2025-05-12
 *
 * @copyright Copyright (c) 2025
 */
#pragma once

#include <HotBeanEngine/application/managers/ecs_manager.hpp>
#include <HotBeanEngine/core/iserialization_reader.hpp>

namespace HBE::Factories {
    using Core::EntityID;

    /**
     * @brief Interface for creating and registering components.
     * Provides methods for component registration and format-agnostic deserialization.
     */
    class ComponentFactoryBase {
    protected:
        std::shared_ptr<Application::Managers::ECSManager> m_ecs_manager;

        ComponentFactoryBase() = default;

    public:
        virtual ~ComponentFactoryBase() = default;
        virtual void RegisterComponents() = 0;
        virtual void CreateComponent(const std::string &component_name, Core::ISerializationReader &reader,
                                     EntityID parent_entity, EntityID entity) = 0;

        void SetECSManager(std::shared_ptr<Application::Managers::ECSManager> ecs_manager) {
            m_ecs_manager = ecs_manager;
        }

        template <typename T, typename... Args>
        void AddComponent(EntityID entity, Core::ISerializationReader &reader, const Args &...args) {
            static_assert(std::is_base_of_v<Core::IComponent, T> && "T must inherit from IComponent");

            m_ecs_manager->AddComponent<T>(entity, T(args...));
            m_ecs_manager->GetComponent<T>(entity).Deserialize(reader);
        }
    };
} // namespace HBE::Factories