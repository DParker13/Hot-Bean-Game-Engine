/**
 * @file game_module.hpp
 * @author Daniel Parker (DParker13)
 * @brief Helper header for implementing a native game module.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <memory>
#include <type_traits>
#include <vector>

#include <HotBeanEngine/core/script_base.hpp>

/**
 * @def HBE_MODULE_API
 * @brief Export decoration for game module entry points supplied by the engine.
 */
#if defined(_WIN32)
    #define HBE_MODULE_API extern "C" __declspec(dllexport)
    #define HBE_MODULE_LOCAL
#else
    #define HBE_MODULE_API extern "C" __attribute__((visibility("default")))
    #define HBE_MODULE_LOCAL __attribute__((visibility("hidden")))
#endif

namespace HBE::Application::Modules {
    /// @brief Factory function type for creating script instances.
    using ScriptFactory = std::unique_ptr<Core::ScriptBase> (*)();

    /// @brief Registration entry associating a script name with its factory function.
    /// @param name Name used to identify the script type.
    /// @param factory Function that creates a new script instance.
    struct ScriptRegistration {
        const char *name;
        ScriptFactory factory;
    };

    /// @brief Gets the script registrations for this game module.
    /// @return Reference to the vector of script registrations.
    HBE_MODULE_LOCAL std::vector<ScriptRegistration> &GetScriptRegistrations();

    template <typename T>
    class ScriptRegistrar {
    public:
        /// @brief Registers a script type with the module.
        /// @param name Name used to identify the script type.
        explicit ScriptRegistrar(const char *name) {
            static_assert(std::is_base_of_v<Core::ScriptBase, T>, "T must inherit from HBE::Core::ScriptBase");
            GetScriptRegistrations().push_back(
                {name, []() -> std::unique_ptr<Core::ScriptBase> { return std::make_unique<T>(); }});
        }
    };
} // namespace HBE::Application::Modules

#define HBE_MODULE_DETAIL_CONCAT_IMPL(a, b) a##b
#define HBE_MODULE_DETAIL_CONCAT(a, b) HBE_MODULE_DETAIL_CONCAT_IMPL(a, b)

/// @brief Register a script type with an explicit name in this game module.
/// @param Type The script type to register
/// @param Name The name to associate with the script type
#define HBE_REGISTER_SCRIPT_AS(Type, Name)                                                                             \
    namespace {                                                                                                        \
        const ::HBE::Application::Modules::ScriptRegistrar<Type> HBE_MODULE_DETAIL_CONCAT(hbe_script_registrar_,       \
                                                                                          __COUNTER__){Name};          \
    }

/// @brief Register a script type using its spelling as the script name.
/// @param Type The script type to register
#define HBE_REGISTER_SCRIPT(Type) HBE_REGISTER_SCRIPT_AS(Type, #Type)
