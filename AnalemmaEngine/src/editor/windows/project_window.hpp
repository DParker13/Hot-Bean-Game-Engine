/**
 * @file project_window.hpp
 * @author Daniel Parker (DParker13)
 * @brief Window for managing a project's settings and properties.
 * @version 0.1
 * @date 2026-04-13
 *
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/editor/window_base.hpp>

#include "../managers/project_manager.hpp"

namespace AE::Editor {
    /**
     * @class ProjectWindow
     * @brief Window for managing a project's settings and properties.
     *
     * Provides a user interface for specifying project details and managing an existing project.
     */
    class ProjectWindow : public WindowBase {
    private:
        std::shared_ptr<Managers::ProjectManager> m_project_manager = nullptr;
        Core::Project m_project;
        bool m_was_opened = false;

    public:
        ProjectWindow(std::shared_ptr<Managers::ProjectManager> project_manager)
            : WindowBase("Project", false, true), m_project_manager(project_manager), m_project() {}
        ~ProjectWindow() = default;

        void RenderWindow() override;
    };
} // namespace AE::Editor