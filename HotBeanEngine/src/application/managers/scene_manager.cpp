/**
 * @file scene_manager.cpp
 * @author Daniel Parker (DParker13)
 * @brief Scene manager for handling scene loading and unloading.
 * @version 0.1
 * @date 2025-02-23
 *
 * @copyright Copyright (c) 2025
 */

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/application/managers/scene_manager.hpp>

namespace HBE::Application::Managers {
    /// @brief Loads a scene into the scene manager.
    /// @param scene The scene to load.
    /// @return True if the scene was successfully loaded, false otherwise.
    bool SceneManager::LoadScene(std::shared_ptr<Scene> scene) {
        if (!scene) {
            LOG(LoggingType::Error, "Scene is null");
            return false;
        }

        // Unload current scene if a new one is being loaded
        if (m_current_scene && m_current_scene != scene) {
            UnloadScene();
        }
        else if (m_current_scene == scene) {
            LOG(LoggingType::Info, "Scene is already loaded: " + m_current_scene->GetName());
            return true;
        }

        DeserializeSceneEntities(scene);
        m_current_scene = scene;

        LOG(LoggingType::Info, "Scene loaded.");
        return true;
    }

    /// @brief Loads a registered scene by name.
    /// @param name The name of the scene to load.
    /// @return True if the scene was successfully loaded, false otherwise.
    bool SceneManager::LoadScene(std::string name) {
        auto scene = GetRegisteredScene(name);
        if (!scene) {
            LOG(LoggingType::Error, "Scene not found: " + name);
            return false;
        }

        return LoadScene(scene);
    }

    /// @brief Unloads the current scene, performing necessary teardown and cleanup.
    void SceneManager::UnloadScene() {
        if (m_current_scene) {
            LOG(LoggingType::Info, "Unloading scene \"" + m_current_scene->GetName() + "\" from file");

            // Scene teardown happens through entity destruction (e.g. script OnDestroy hooks)
            g_ecs.DestroyAllEntities();

            m_current_scene.reset();
        }
    }

    /// @brief Gets the current active scene.
    /// @return The current scene, or nullptr if no scene is loaded.
    std::shared_ptr<Scene> SceneManager::GetCurrentScene() const { return m_current_scene; }

    /// @brief Checks if a scene is registered.
    /// @param scene The scene to check.
    /// @return True if the scene is registered, false otherwise.
    bool SceneManager::IsSceneRegistered(std::shared_ptr<Scene> scene) {
        if (!scene) {
            LOG(LoggingType::Error, "Scene is null");
            return false;
        }

        return IsSceneRegistered(scene->GetName());
    }

    /// @brief Checks if a scene is registered by its name.
    /// @param name The name of the scene to check.
    /// @return True if the scene is registered, false otherwise.
    bool SceneManager::IsSceneRegistered(std::string name) { return m_scenes.count(name) > 0; }

    /// @brief Retrieves a registered scene by name.
    /// @param name The name of the scene to retrieve.
    /// @return The registered scene, or nullptr if not registered.
    std::shared_ptr<Scene> SceneManager::GetRegisteredScene(std::string_view name) {
        auto it = m_scenes.find(std::string(name));
        return it != m_scenes.end() ? it->second : nullptr;
    }

    /// @brief Registers a scene with the scene manager.
    /// @param scene The scene to register.
    /// @return True if the scene was successfully registered, false if it was already registered.
    bool SceneManager::RegisterScene(std::shared_ptr<Scene> scene) {
        if (IsSceneRegistered(scene)) {
            LOG(LoggingType::Warning, "Scene with that name already registered!");
            return false;
        }

        m_scenes.emplace(scene->GetName(), scene);
        return true;
    }

    /// @brief Unregisters a scene.
    /// @param scene The scene to unregister.
    void SceneManager::UnregisterScene(std::shared_ptr<Scene> scene) {
        if (!IsSceneRegistered(scene)) {
            LOG(LoggingType::Warning, "Scene with that name isn't registered!");
            return;
        }

        m_scenes.erase(scene->GetName());
    }

    /// @brief Unregisters a scene by name.
    /// @param name The name of the scene to unregister.
    void SceneManager::UnregisterScene(std::string name) {
        if (!IsSceneRegistered(name)) {
            LOG(LoggingType::Warning, "Scene with that name isn't registered!");
            return;
        }

        m_scenes.erase(name);
    }

    /// @brief Switches to the specified scene.
    /// @param scene The scene to switch to.
    void SceneManager::SwitchScene(std::shared_ptr<Scene> scene) {
        assert(scene && "Scene is null.");

        SwitchScene(scene->GetName());
    }

    /// @brief Switches to the specified scene by name.
    /// @param name The name of the scene to switch to.
    void SceneManager::SwitchScene(std::string name) {
        assert(m_scenes.find(name) != m_scenes.end() && "Scene with that name does not exist.");
        LOG(LoggingType::Info, "Switching to scene: " + name);

        // Loads the new scene
        LoadScene(m_scenes[name]);
    }

    /// @brief Serializes the specified scene and its entities.
    /// @param path The file path to serialize the scene to.
    /// @param scene The scene to serialize.
    void SceneManager::SerializeScene(std::shared_ptr<Scene> scene) {
        if (!scene) {
            LOG(LoggingType::Warning, "No scene to serialize.");
            return;
        }

        // Serialize scene first, then append entities to file
        if (auto scene_serializer = g_app.GetSerializationManager().GetSerializer("BasicSerializer")) {
            scene_serializer->Serialize(scene->GetFilePath(), *scene);
            LOG(LoggingType::Info, "Scene \"" + scene->GetName() + "\" serialized.");
        }
        if (auto entity_serializer = g_app.GetSerializationManager().GetSerializer("EntitySerializer")) {
            entity_serializer->Serialize(scene->GetFilePath(), *scene, true);
            LOG(LoggingType::Info, "Scene \"" + scene->GetName() + "\" entities serialized.");
        }
    }

    /// @brief Deserializes a scene from the specified file path.
    /// @param path The file path to the scene to deserialize.
    /// @param load_entities Whether to load the entities in the scene.
    /// @return The deserialized scene, or nullptr if deserialization failed.
    void SceneManager::DeserializeAndRegisterScene(std::filesystem::path path) {
        if (std::filesystem::exists(path) == false) {
            LOG(LoggingType::Warning, "Scene file does not exist: " + path.string());
            return;
        }

        auto scene = std::make_shared<Scene>(path);
        if (auto scene_serializer = g_app.GetSerializationManager().GetSerializer("BasicSerializer")) {
            bool success = scene_serializer->Deserialize(path, *scene);
            if (success) {
                LOG(LoggingType::Info, "Scene \"" + scene->GetName() + "\" deserialized.");
            }
            else {
                return;
            }
        }

        RegisterScene(scene);
    }

    /// @brief Deserializes the entities of a given scene.
    /// @param scene The scene whose entities are to be deserialized.
    void SceneManager::DeserializeSceneEntities(std::shared_ptr<Scene> scene) {
        if (auto entity_serializer = g_app.GetSerializationManager().GetSerializer("EntitySerializer")) {
            entity_serializer->Deserialize(scene->GetFilePath(), *scene);
            LOG(LoggingType::Info, "Scene \"" + scene->GetName() + "\" entities deserialized.");
        }
    }

    /// @brief Registers all scenes found in the specified directory.
    /// @param directory The directory containing scene files to register.
    void SceneManager::RegisterAllScenesInDirectory(std::filesystem::path directory) {
        if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) {
            LOG(LoggingType::Warning, "Invalid scenes directory: " + directory.string());
            return;
        }

        // Iterate through all files in the directory and attempt to deserialize and register them as scenes.
        int i = 0;
        for (const auto &entry : std::filesystem::directory_iterator(directory)) {
            if (!entry.is_regular_file()) {
                continue;
            }
            auto scene_path = entry.path();
            DeserializeAndRegisterScene(scene_path);
            i++;
        }
        LOG(LoggingType::Info, std::to_string(i) + " scenes registered from directory: " + directory.string());
    }
} // namespace HBE::Application::Managers