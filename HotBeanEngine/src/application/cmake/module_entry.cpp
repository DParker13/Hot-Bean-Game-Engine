/**
 * @file module_entry.cpp
 * @brief Engine-provided registration entry point compiled into each game module.
 */

#include <HotBeanEngine/application/game_module.hpp>
#include <HotBeanEngine/application/managers/module_manager.hpp>

namespace HBE::Application::Modules {
    std::vector<ScriptRegistration> &GetScriptRegistrations() {
        static std::vector<ScriptRegistration> registrations;
        return registrations;
    }
} // namespace HBE::Application::Modules

HBE_MODULE_API bool RegisterGameModule(HBE::Application::Managers::ModuleManager &module_manager) {
    for (const auto &registration : HBE::Application::Modules::GetScriptRegistrations()) {
        module_manager.RegisterScriptFactory(registration.name, registration.factory);
    }
    return true;
}
