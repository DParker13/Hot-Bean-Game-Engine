/**
 * @file example_scene_setup_script.hpp
 * @author Daniel Parker (DParker13)
 * @brief Example native script for setting up the example scene.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <vector>

#include <HotBeanEngine/HotBeanEngine.hpp>

namespace Scripts {
    /// @brief Tests physics interactions by spawning dynamic boxes and a static floor.
    class ExampleSceneSetupScript : public HBE::Core::ScriptBase {
    public:
        void OnStart() override;
    };
} // namespace Scripts
