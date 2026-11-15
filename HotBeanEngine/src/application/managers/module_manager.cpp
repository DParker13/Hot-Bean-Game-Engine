/**
 * @file module_manager.cpp
 * @author Daniel Parker (DParker13)
 * @brief Loads and unloads native game modules (shared libraries) at runtime.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/application/managers/module_manager.hpp>

#include <utility>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <dlfcn.h>
#endif

namespace HBE::Application::Managers {
    using Core::LoggingType;

    namespace {
        // Platform-specific module prefix and extension
#ifdef _WIN32
        constexpr const char *MODULE_PREFIX = "";
        constexpr const char *MODULE_EXTENSION = ".dll";
#elif defined(__APPLE__)
        constexpr const char *MODULE_PREFIX = "lib";
        constexpr const char *MODULE_EXTENSION = ".dylib";
#else
        constexpr const char *MODULE_PREFIX = "lib";
        constexpr const char *MODULE_EXTENSION = ".so";
#endif

        /// @brief Opens a dynamic library at the specified path.
        /// @param path The path to the dynamic library.
        /// @return A handle to the opened library, or nullptr if opening failed.
        void *OpenLibrary(const std::filesystem::path &path) {
#ifdef _WIN32
            return static_cast<void *>(LoadLibraryW(path.wstring().c_str()));
#else
            return dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
#endif
        }

        /// @brief Closes a previously opened dynamic library.
        /// @param handle The handle to the dynamic library to close.
        void CloseLibrary(void *handle) {
#ifdef _WIN32
            FreeLibrary(static_cast<HMODULE>(handle));
#else
            dlclose(handle);
#endif
        }

        /// @brief Retrieves the last error message from the dynamic library system.
        /// @return A string describing the last error.
        std::string GetLibraryError() {
#ifdef _WIN32
            return "Error code " + std::to_string(GetLastError());
#else
            const char *error = dlerror();
            return error ? std::string(error) : std::string("Unknown error");
#endif
        }
    } // namespace

    ModuleManager::~ModuleManager() { UnloadModule(); }

    /// @brief Resolves the full path to a module, considering platform-specific prefixes and extensions.
    /// @param path The initial path to the module.
    /// @return The resolved path if the module exists, or an empty path if it cannot be found.
    std::filesystem::path ModuleManager::ResolveModulePath(const std::filesystem::path &path) {
        // Check if the given path exists and is a regular file. If so, return it as-is.
        if (std::filesystem::exists(path) && std::filesystem::is_regular_file(path)) {
            return path;
        }

        // Try appending the platform extension ("bin/module" -> "bin/module.so")
        std::filesystem::path with_extension = path;
        with_extension += MODULE_EXTENSION;
        if (std::filesystem::exists(with_extension)) {
            return with_extension;
        }

        // Try the platform prefix and extension ("bin/module" -> "bin/libmodule.so")
        std::filesystem::path with_prefix =
            path.parent_path() / (MODULE_PREFIX + path.filename().string() + MODULE_EXTENSION);
        if (std::filesystem::exists(with_prefix)) {
            return with_prefix;
        }

        return {};
    }

    /// @brief Retrieves a symbol from the loaded module.
    /// @param name The name of the symbol to retrieve.
    /// @return A pointer to the symbol, or nullptr if the symbol cannot be found.
    void *ModuleManager::GetSymbol(const char *name) const {
        if (!m_module_handle) {
            return nullptr;
        }

        // Retrieve the symbol from the loaded module using platform-specific functions.
#ifdef _WIN32
        return reinterpret_cast<void *>(GetProcAddress(static_cast<HMODULE>(m_module_handle), name));
#else
        return dlsym(m_module_handle, name);
#endif
    }

    /// @brief Loads a game module from the specified path.
    /// @param path The path to the game module to load.
    /// @return True if the module was successfully loaded, false otherwise.
    bool ModuleManager::LoadModule(const std::filesystem::path &path) {
        UnloadModule();

        std::filesystem::path resolved_path = ResolveModulePath(path);
        if (resolved_path.empty()) {
            LOG(LoggingType::ERROR, "Game module not found: " + path.string());
            return false;
        }

        LOG(LoggingType::INFO, "Loading game module: " + resolved_path.string());

        m_module_handle = OpenLibrary(resolved_path);
        if (!m_module_handle) {
            LOG(LoggingType::ERROR, "Failed to load game module: " + GetLibraryError());
            return false;
        }

        auto register_fn = reinterpret_cast<RegisterGameModuleFn>(GetSymbol("RegisterGameModule"));
        if (!register_fn) {
            LOG(LoggingType::ERROR, "Game module does not export RegisterGameModule: " + resolved_path.string());
            CloseLibrary(m_module_handle);
            m_module_handle = nullptr;
            return false;
        }

        m_module_path = resolved_path;

        if (!register_fn(*this)) {
            LOG(LoggingType::ERROR, "RegisterGameModule failed for: " + resolved_path.string());
            UnloadModule();
            return false;
        }

        LOG(LoggingType::INFO, "Game module loaded: " + resolved_path.string());
        return true;
    }

    /// @brief Unloads the game module, cleaning up any resources it registered.
    void ModuleManager::UnloadModule() {
        if (!m_module_handle) {
            return;
        }

        LOG(LoggingType::INFO, "Unloading game module: " + m_module_path.string());

        // Destroy module-owned objects (e.g. script instances) before closing the library
        for (auto &[id, callback] : m_pre_unload_callbacks) {
            callback();
        }

        // Unregister module-provided scenes, unloading the current scene if it belongs to the module
        auto &scene_manager = g_app.GetSceneManager();
        for (const auto &scene_name : m_module_scene_names) {
            auto current_scene = scene_manager.GetCurrentScene();
            if (current_scene && current_scene->m_name == scene_name) {
                scene_manager.ClearCurrentScene();
            }

            scene_manager.UnregisterScene(scene_name);
        }

        m_module_scene_names.clear();
        m_script_factories.clear();

        // Allow the module to clean up anything else it registered (e.g. custom systems)
        if (auto unregister_fn = reinterpret_cast<UnregisterGameModuleFn>(GetSymbol("UnregisterGameModule"))) {
            unregister_fn();
        }

        g_app.GetEventManager().Clear();

        CloseLibrary(m_module_handle);
        m_module_handle = nullptr;
        m_module_path.clear();

        LOG(LoggingType::INFO, "Game module unloaded.");
    }

    /// @brief Check if a script with the given name has been registered by the module.
    /// @param name Name of the script to check.
    /// @return true if the script is registered, false otherwise.
    bool ModuleManager::HasScript(const std::string &name) const {
        return m_script_factories.find(name) != m_script_factories.end();
    }

    /// @brief Create a new instance of a registered script.
    /// @param name Registered script name.
    /// @return New script instance, or nullptr if the name is not registered.
    std::unique_ptr<Core::ScriptBase> ModuleManager::CreateScript(const std::string &name) const {
        auto it = m_script_factories.find(name);
        if (it == m_script_factories.end()) {
            return nullptr;
        }

        return it->second();
    }

    /// @brief Register a scene provided by the module with the SceneManager.
    /// @param scene Shared pointer to the scene to register. Must not be null.
    void ModuleManager::RegisterScene(std::shared_ptr<Core::Scene> scene) {
        if (!scene) {
            LOG(LoggingType::ERROR, "Cannot register null scene from game module.");
            return;
        }

        g_app.GetSceneManager().RegisterScene(scene);
        m_module_scene_names.push_back(scene->m_name);
    }

    /// @brief Add a callback to be invoked before the module is unloaded.
    /// @param callback Function to call before unloading the module.
    /// @return Callback id for later removal.
    size_t ModuleManager::AddPreUnloadCallback(std::function<void()> callback) {
        size_t id = m_next_callback_id++;
        m_pre_unload_callbacks[id] = std::move(callback);
        return id;
    }

    /// @brief Remove a previously added pre-unload callback.
    /// @param id Callback id returned by AddPreUnloadCallback.
    void ModuleManager::RemovePreUnloadCallback(size_t id) { m_pre_unload_callbacks.erase(id); }
} // namespace HBE::Application::Managers
