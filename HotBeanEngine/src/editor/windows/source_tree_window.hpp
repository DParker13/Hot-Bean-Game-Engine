/**
 * @file source_tree_window.hpp
 * @author Daniel Parker (DParker13)
 * @brief Window for managing the project source tree.
 * @version 0.1
 * @date 2026-12-02
 *
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <HotBeanEngine/editor/window_base.hpp>

namespace HBE::Editor {
    namespace Managers {
        class ProjectManager;
    }

    /**
     * @class SourceTreeWindow
     * @brief Window for managing the source tree.
     *
     * Provides a user interface for viewing and managing the project's source files.
     */
    class SourceTreeWindow : public WindowBase {
    private:
        Managers::ProjectManager &m_project_manager;

    public:
        SourceTreeWindow(Managers::ProjectManager &project_manager)
            : WindowBase("Source Tree", true, true), m_project_manager(project_manager) {}
        ~SourceTreeWindow() = default;

        void RenderWindow() override;
    };
} // namespace HBE::Editor