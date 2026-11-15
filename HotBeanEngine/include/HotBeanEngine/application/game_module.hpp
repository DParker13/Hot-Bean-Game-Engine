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
#else
    #define HBE_MODULE_API extern "C" __attribute__((visibility("default")))
#endif

#if defined(_WIN32)
    #define HBE_MODULE_LOCAL
#else
    #define HBE_MODULE_LOCAL __attribute__((visibility("hidden")))
#endif

namespace HBE::Application::Modules {
    using ScriptFactory = std::unique_ptr<Core::ScriptBase> (*)();

    struct ScriptRegistration {
        const char *name;
        ScriptFactory factory;
    };

    HBE_MODULE_LOCAL std::vector<ScriptRegistration> &GetScriptRegistrations();

    template <typename T>
    class ScriptRegistrar {
    public:
        explicit ScriptRegistrar(const char *name) {
            static_assert(std::is_base_of_v<Core::ScriptBase, T>, "T must inherit from HBE::Core::ScriptBase");
            GetScriptRegistrations().push_back(
                {name, []() -> std::unique_ptr<Core::ScriptBase> { return std::make_unique<T>(); }});
        }
    };
} // namespace HBE::Application::Modules

#define HBE_MODULE_DETAIL_CONCAT_IMPL(a, b) a##b
#define HBE_MODULE_DETAIL_CONCAT(a, b) HBE_MODULE_DETAIL_CONCAT_IMPL(a, b)

/**
 * @brief Register a script type with an explicit name in this game module.
 *
 * Place this macro in one source file after the script type is defined.
 */
#define HBE_REGISTER_SCRIPT_AS(Type, Name)                                                                                       \
    namespace {                                                                                                                 \
        const ::HBE::Application::Modules::ScriptRegistrar<Type>                                                               \
            HBE_MODULE_DETAIL_CONCAT(hbe_script_registrar_, __COUNTER__){Name};                                                 \
    }

/**
 * @brief Register a script type using its spelling as the script name.
 *
 * For example, `HBE_REGISTER_SCRIPT(Game::PlayerScript)` registers the name
 * `Game::PlayerScript`.
 */
#define HBE_REGISTER_SCRIPT(Type) HBE_REGISTER_SCRIPT_AS(Type, #Type)
