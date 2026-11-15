/**
 * @file scene_manager.hpp
 * @author Daniel Parker (DParker13)
 * @brief Manages game scenes and scene transitions.
 * @version 0.1
 * @date 2025-10-11
 *
 * @copyright Copyright (c) 2025
 */
#pragma once

#include <memory>

#include <HotBeanEngine/application/managers/ecs_manager.hpp>
#include <HotBeanEngine/application/managers/serialization_manager.hpp>

namespace HBE::Application::Managers {
    using Core::Scene;

    /**
     * @brief Manages game scenes and scene transitions.
     * Handles scene loading, unloading, and switching.
     */
    class SceneManager {
    private:
        /// @brief Current scene
        std::shared_ptr<Scene> m_current_scene;

    public:
        /// @brief Map of names to scenes
        std::unordered_map<std::string, std::shared_ptr<Scene>> m_scenes;

        SceneManager() = default;
        ~SceneManager() = default;

        void LoadScene(std::shared_ptr<Scene> scene);
        void UnloadScene();

        /// @brief Unload and release the current scene, if any.
        void ClearCurrentScene();

        std::shared_ptr<Scene> GetCurrentScene() const;

        bool IsSceneRegistered(std::shared_ptr<Scene> scene);
        bool IsSceneRegistered(std::string_view name);

        /**
         * @brief Get a registered scene by name.
         * @return The registered scene, or nullptr if not registered.
         */
        std::shared_ptr<Scene> GetRegisteredScene(std::string_view name);

        void RegisterScene(std::shared_ptr<Scene> scene);
        void UnregisterScene(std::shared_ptr<Scene> scene);
        void UnregisterScene(std::string_view name);
        void RemoveScene(std::string name);
        void RemoveScene(std::shared_ptr<Scene> scene);
        void SwitchScene(std::shared_ptr<Scene> scene);
        void SwitchScene(std::string name);
        void SerializeScene();
    };
} // namespace HBE::Application::Managers