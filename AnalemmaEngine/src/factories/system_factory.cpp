#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/factories/system_factory.hpp>
#include <AnalemmaEngine/systems/all_systems.hpp>

namespace AE::Factories {
    using namespace Systems;

    void SystemFactory::RegisterSystems() {
        // Input
        g_ecs.RegisterSystem<PlayerControllerSystem>();

        // Physics
        g_ecs.RegisterSystem<PhysicsSystem>();
        g_ecs.RegisterSystem<CollisionSystem>();

        // Rendering
        g_ecs.RegisterSystem<ShapeSystem>();
        g_ecs.RegisterSystem<TextSystem>();
        g_ecs.RegisterSystem<InteractSystem>();

        // Scripting
        g_ecs.RegisterSystem<ScriptSystem>();
    }
} // namespace AE::Factories