/**
 * @file scene_window.hpp
 * @author Daniel Parker (DParker13)
 * @brief Window for browsing and selecting scenes.
 * @version 0.1
 * @date 2026-06-13
 *
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <HotBeanEngine/application/application.hpp>
#include <vector>

#include "../managers/project_manager.hpp"
#include "property_window.hpp"

namespace HBE::Editor {

    /// @brief Window for browsing and managing scenes.
    class SceneWindow : public WindowBase {
    private:
        std::shared_ptr<Managers::ProjectManager> m_project_manager;
        std::vector<std::shared_ptr<Core::Scene>> m_delete_scene;

    public:
        SceneWindow(std::shared_ptr<Managers::ProjectManager> project_manager)
            : WindowBase("Scenes"), m_project_manager(project_manager) {}
        ~SceneWindow() = default;

        void RenderWindow() override;

        void AddScene();
        void OpenScene();
        void RemoveScene(std::shared_ptr<Core::Scene> scene);

    private:
        void RenderSceneList();
    };
} // namespace HBE::Editor