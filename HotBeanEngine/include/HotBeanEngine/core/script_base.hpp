/**
 * @file script_base.hpp
 * @author Daniel Parker (DParker13)
 * @brief Base class for native C++ scripts attached to entities.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <SDL3/SDL.h>

#include <HotBeanEngine/core/entity.hpp>

namespace HBE::Core {
    /**
     * @brief Base class for per-entity native scripts.
     *
     * Scripts are compiled C++ classes registered by a game module and attached to
     * entities through the Script component. The ScriptSystem instantiates one
     * script instance per entity and forwards game loop hooks to it.
     *
     * @warning ScriptBase instances live inside the loaded game module. They must be
     * destroyed before the module is unloaded (handled by ScriptSystem/ModuleManager).
     */
    class ScriptBase {
    public:
        /// @brief Entity this script instance is attached to. Set by ScriptSystem before OnStart().
        EntityID m_entity = 0;

        virtual ~ScriptBase() = default;

        /// @brief Called once after the script is attached and the scene has started.
        virtual void OnStart() {}

        /// @brief Called every frame while the application is playing.
        virtual void OnUpdate() {}

        /// @brief Called at a fixed timestep while the application is playing.
        virtual void OnFixedUpdate() {}

        /// @brief Called for each SDL event while the application is playing.
        virtual void OnEvent(SDL_Event &event) {}

        /// @brief Called before the script instance is destroyed (entity removed, scene unloaded, or module unloaded).
        virtual void OnDestroy() {}
    };
} // namespace HBE::Core
