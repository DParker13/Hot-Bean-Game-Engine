/**
 * @file module_entry.cpp
 * @brief Engine-provided registration entry point compiled into each game module.
 */

#include <HotBeanEngine/application/game_module.hpp>
#include <HotBeanEngine/application/managers/module_manager.hpp>

namespace HBE::Application::Modules {
    /// @brief Gets the script registrations for this game module.
    /// @return Reference to the vector of script registrations.
    std::vector<ScriptRegistration> &GetScriptRegistrations() {
        static std::vector<ScriptRegistration> registrations;
        return registrations;
    }
} // namespace HBE::Application::Modules

/// @brief Registers this game module's scripts with the module manager.
/// @param module_manager Module manager that receives the script factories.
/// @return True when registration completes successfully.
HBE_MODULE_API bool RegisterGameModule(HBE::Application::Managers::ModuleManager &module_manager) {
    for (const auto &registration : HBE::Application::Modules::GetScriptRegistrations()) {
        module_manager.RegisterScriptFactory(registration.name, registration.factory);
    }
    return true;
}
