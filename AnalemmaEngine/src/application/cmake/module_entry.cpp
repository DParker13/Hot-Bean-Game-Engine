/**
 * @file module_entry.cpp
 * @brief Engine-provided registration entry point compiled into each game module.
 */

#include <AnalemmaEngine/application/game_module.hpp>
#include <AnalemmaEngine/application/managers/module_manager.hpp>

namespace AE::Application::Modules {
    /// @brief Gets the script registrations for this game module.
    /// @return Reference to the vector of script registrations.
    std::vector<ScriptRegistration> &GetScriptRegistrations() {
        static std::vector<ScriptRegistration> registrations;
        return registrations;
    }
} // namespace AE::Application::Modules

/// @brief Registers this game module's scripts with the module manager.
/// @param module_manager Module manager that receives the script factories.
/// @return True when registration completes successfully.
AE_MODULE_API bool RegisterGameModule(AE::Application::Managers::ModuleManager &module_manager) {
    for (const auto &registration : AE::Application::Modules::GetScriptRegistrations()) {
        module_manager.RegisterScriptFactory(registration.name, registration.factory);
    }
    return true;
}
