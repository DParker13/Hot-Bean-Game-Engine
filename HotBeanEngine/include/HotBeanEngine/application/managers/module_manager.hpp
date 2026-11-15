/**
 * @file module_manager.hpp
 * @author Daniel Parker (DParker13)
 * @brief Loads and unloads native game modules (shared libraries) at runtime.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include <HotBeanEngine/core/scene.hpp>
#include <HotBeanEngine/core/script_base.hpp>

namespace HBE::Application::Managers {
    class ModuleManager;

    /// @brief Entry point signature every game module must export as `RegisterGameModule`.
    using RegisterGameModuleFn = bool (*)(ModuleManager &);

    /// @brief Optional entry point signature a game module may export as `UnregisterGameModule`.
    using UnregisterGameModuleFn = void (*)();

    /**
     * @brief Manages a runtime-loaded native game module (shared library).
     *
     * A game module is a shared library built against the engine that exports
     * `extern "C" bool RegisterGameModule(ModuleManager &)`. The engine-generated entry
     * point registers script factories collected by `HBE_REGISTER_SCRIPT`. The module is
     * loaded when a project that
     * declares one is opened and unloaded when the project is closed or the application exits.
     *
     * Unload ordering matters: anything whose code lives inside the module (script
     * instances, module-registered scenes) must be destroyed before the library is closed.
     * Systems holding module-created objects register pre-unload callbacks to do so.
     */
    class ModuleManager {
    public:
        using ScriptFactory = std::function<std::unique_ptr<Core::ScriptBase>()>;

        ModuleManager() = default;
        ~ModuleManager();

        ModuleManager(const ModuleManager &) = delete;
        ModuleManager &operator=(const ModuleManager &) = delete;

        /**
         * @brief Load a game module and call its RegisterGameModule entry point.
         * Any previously loaded module is unloaded first.
         *
         * @param path Path to the shared library. May omit the platform prefix/extension
         * (e.g. "bin/example_module" resolves to "bin/libexample_module.so" on Linux).
         * @return true if the module was loaded and registered successfully.
         */
        bool LoadModule(const std::filesystem::path &path);

        /**
         * @brief Unload the current module, destroying module-owned objects first.
         *
         * Runs pre-unload callbacks (destroys script instances), unregisters
         * module-registered scenes, calls the module's optional UnregisterGameModule
         * entry point, then closes the library.
         */
        void UnloadModule();

        /// @brief Whether a game module is currently loaded.
        bool IsModuleLoaded() const { return m_module_handle != nullptr; }

        /// @brief Path of the currently loaded module (empty when none is loaded).
        const std::filesystem::path &GetModulePath() const { return m_module_path; }

        /**
         * @brief Register a script type under a name. Called by the module's entry point.
         * @tparam T ScriptBase type inheriting HBE::Core::ScriptBase.
         * @param name Name referenced by Script components.
         */
        template <typename T>
        void RegisterScript(const std::string &name) {
            static_assert(std::is_base_of_v<Core::ScriptBase, T>, "T must inherit from HBE::Core::ScriptBase");
            RegisterScriptFactory(name,
                                  []() -> std::unique_ptr<Core::ScriptBase> { return std::make_unique<T>(); });
        }

        /// @brief Register a script factory provided by a loaded game module.
        void RegisterScriptFactory(const std::string &name, ScriptFactory factory) {
            m_script_factories[name] = std::move(factory);
        }

        /// @brief Whether a script with the given name has been registered.
        bool HasScript(const std::string &name) const;

        /**
         * @brief Create a new instance of a registered script.
         * @param name Registered script name.
         * @return New script instance, or nullptr if the name is not registered.
         */
        std::unique_ptr<Core::ScriptBase> CreateScript(const std::string &name) const;

        /**
         * @brief Register a scene provided by the module with the SceneManager.
         * The scene is tracked so it can be unregistered before the module is unloaded.
         */
        void RegisterScene(std::shared_ptr<Core::Scene> scene);

        /**
         * @brief Add a callback invoked before the module is unloaded.
         * @return Callback id for later removal.
         */
        size_t AddPreUnloadCallback(std::function<void()> callback);

        /// @brief Remove a previously added pre-unload callback.
        void RemovePreUnloadCallback(size_t id);

        /**
         * @brief Resolve a module path, trying platform-specific prefixes/extensions
         * (e.g. "bin/module" resolves to "bin/libmodule.so" on Linux).
         * @return The resolved path, or an empty path if no candidate exists.
         */
        static std::filesystem::path ResolveModulePath(const std::filesystem::path &path);

    private:
        void *GetSymbol(const char *name) const;

        void *m_module_handle = nullptr;
        std::filesystem::path m_module_path;
        std::unordered_map<std::string, ScriptFactory> m_script_factories;
        std::vector<std::string> m_module_scene_names;
        std::unordered_map<size_t, std::function<void()>> m_pre_unload_callbacks;
        size_t m_next_callback_id = 0;
    };
} // namespace HBE::Application::Managers
