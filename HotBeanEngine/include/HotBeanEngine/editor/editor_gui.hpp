/**
 * @file gui_manager.hpp
 * @author Daniel Parker (DParker13)
 * @brief Manages the creation and destruction of GUI elements.
 * @version 0.1
 * @date 2025-02-23
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <HotBeanEngine/editor/editor_gui_base.hpp>
#include <HotBeanEngine/editor/window_base.hpp>

namespace HBE::Editor {
    class Menu;
    class ControlBar;
    namespace Managers {
        class ProjectManager;
        class BuildManager;
    } // namespace Managers

    /**
     * @brief Manages ImGui-based editor interface
     *
     * Handles editor windows, docking layout, and GUI rendering.
     * Provides development tools and runtime inspection.
     */
    class EditorGUI : public EditorGUIBase {
    private:
        std::map<std::string, std::shared_ptr<WindowBase>> m_windows;
        std::shared_ptr<Managers::ProjectManager> m_project_manager;
        std::shared_ptr<Managers::BuildManager> m_build_manager;
        std::shared_ptr<Menu> m_menu;
        std::shared_ptr<ControlBar> m_control_bar;

        /// @brief Tracks whether the editor window is currently focused.
        bool m_is_focused = false;

        // Camera drag tracking
        bool m_is_dragging = false;
        glm::vec2 m_last_mouse_position = {0.0f, 0.0f};

        void RenderCameraViewports();

    public:
        EditorGUI();
        ~EditorGUI();

        void InitEditorGUI() override;
        void OnApplicationReady() override;
        void OnLog(Core::LoggingType level, std::string_view message) override;

        virtual void OnStart() override {};
        virtual void OnInit() override {};
        virtual void OnPreEvent() override {};
        virtual void OnEvent(SDL_Event &event) override;
        virtual void OnWindowResize(SDL_Event &event) override;
        virtual void OnUpdate() override;
        virtual void OnRender() override;
        virtual void OnPostRender() override {};

    protected:
        virtual void RenderImGui();
        virtual void RenderWindows();
        virtual void SetupDefaultDockingLayout();

    private:
        void MoveCamera(float speed);
    };
} // namespace HBE::Editor