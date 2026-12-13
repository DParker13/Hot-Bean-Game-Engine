#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/factories/system_factory.hpp>
#include <AnalemmaEngine/systems/all_systems.hpp>

namespace AE::Factories {
    using namespace Systems;

    void SystemFactory::RegisterSystems() {
        // TODO: replace this a proper asset management system for fonts and other resources?
        std::filesystem::path font_path = std::filesystem::current_path().parent_path() / "assets" / "fonts" /
                                          "LT_Superior_Mono" / "LTSuperiorMono-Regular.ttf";

        // Input
        g_ecs.RegisterSystem<PlayerControllerSystem>();

        // Physics
        g_ecs.RegisterSystem<PhysicsSystem>();
        g_ecs.RegisterSystem<CollisionSystem>();

        // Rendering
        g_ecs.RegisterSystem<ShapeSystem>();
        g_ecs.RegisterSystem<TextSystem, std::string>(font_path.string());
        g_ecs.RegisterSystem<InteractSystem>();

        // Scripting
        g_ecs.RegisterSystem<ScriptSystem>();
    }
} // namespace AE::Factories