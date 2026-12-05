/**
 * @file editor_gui.cpp
 * @author Daniel Parker (DParker13)
 * @brief Implementation of the editor GUI that integrates all editor windows.
 * Manages ImGui-based interface with docking for entity editing and debugging.
 * @version 0.1
 * @date 2025-10-30
 *
 * @copyright Copyright (c) 2025
 */

#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include <imgui.h>
#include <imgui_internal.h>

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/editor/editor_gui.hpp>

#include "control_bar.hpp"
#include "editor_utils.hpp"
#include "managers/build_manager.hpp"
#include "managers/project_manager.hpp"
#include "menu.hpp"

// Windows
#include "windows/config_window.hpp"
#include "windows/console_window.hpp"
#include "windows/entity_window.hpp"
#include "windows/layer_window.hpp"
#include "windows/project_window.hpp"
#include "windows/property_window.hpp"
#include "windows/scene_window.hpp"
#include "windows/source_tree_window.hpp"

namespace HBE::Editor {
    using namespace Core;
    using namespace Components;

    /// @brief Constructs the EditorGUI, initializing the project manager, menu, control bar, and default windows.
    EditorGUI::EditorGUI() {
        m_project_manager = std::make_shared<Managers::ProjectManager>();
        m_build_manager = std::make_shared<Managers::BuildManager>(m_project_manager);
        m_menu = std::make_shared<Menu>(m_windows, m_project_manager, m_build_manager);
        m_control_bar = std::make_shared<ControlBar>();

        // Create windows
        std::shared_ptr<NewProjectWindow> new_project_window = std::make_shared<NewProjectWindow>(m_project_manager);
        std::shared_ptr<PropertyWindow> property_window = std::make_shared<PropertyWindow>();
        std::shared_ptr<EntityWindow> entity_window = std::make_shared<EntityWindow>(property_window);
        std::shared_ptr<ConsoleWindow> console_window = std::make_shared<ConsoleWindow>();
        std::shared_ptr<LayerWindow> layer_window = std::make_shared<LayerWindow>(property_window);
        std::shared_ptr<ProjectWindow> project_window = std::make_shared<ProjectWindow>(m_project_manager);
        std::shared_ptr<ConfigWindow> config_window = std::make_shared<ConfigWindow>();
        std::shared_ptr<SceneWindow> scene_window = std::make_shared<SceneWindow>(m_project_manager);
        std::shared_ptr<SourceTreeWindow> source_tree_window = std::make_shared<SourceTreeWindow>(*m_project_manager);

        // The order of this stack determines their default docking positions (TODO: Make this configurable)
        m_windows.emplace(entity_window->m_name, entity_window);           // Left 1
        m_windows.emplace(layer_window->m_name, layer_window);             // Left 2
        m_windows.emplace(console_window->m_name, console_window);         // Bottom
        m_windows.emplace(property_window->m_name, property_window);       // Right
        m_windows.emplace(new_project_window->m_name, new_project_window); // New project dialog (not docked)
        m_windows.emplace(project_window->m_name, project_window);         // Project window (not docked)
        m_windows.emplace(config_window->m_name, config_window);           // Config window (not docked)
        m_windows.emplace(scene_window->m_name, scene_window);             // Scene window (not docked)
        m_windows.emplace(source_tree_window->m_name, source_tree_window); // Source tree window (not docked)

        // If no startup project path is specified, open the new project window by default
        if (g_config.GetStartupProjectPath().empty()) {
            new_project_window->m_open = true;
        }
    }

    /// @brief Destroys the EditorGUI, shutting down ImGui and cleaning up resources.
    EditorGUI::~EditorGUI() {
        ImGui_ImplSDLRenderer3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }

    /// @brief Initializes the editor GUI, setting up ImGui context and SDL renderer integration
    void EditorGUI::InitEditorGUI() {
        // Setup ImGui context
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO &io = ImGui::GetIO();
        (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;     // Enable Docking
        io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;   // Enable Multi-Viewport / Platform Windows
        ImGui_ImplSDL3_InitForSDLRenderer(g_app.GetWindow(), g_app.GetRenderer());
        ImGui_ImplSDLRenderer3_Init(g_app.GetRenderer());

        ApplyTheme();
    }

    /// @brief Called when the application is ready, typically used to load the startup project if specified.
    void EditorGUI::OnApplicationReady() {
        if (std::filesystem::exists(g_config.GetStartupProjectPath()) &&
            std::filesystem::is_regular_file(g_config.GetStartupProjectPath())) {
            m_project_manager->LoadProject(g_config.GetStartupProjectPath());
        }
    }

    /// @brief Forwards log messages to relevant editor windows (e.g., console window)
    /// @param level The logging level of the message (e.g., info, warning, error)
    /// @param message The log message to be forwarded to the editor windows
    void EditorGUI::OnLog(LoggingType level, std::string_view message) {
        // Forward log messages to windows that need them
        for (auto &[name, window] : m_windows) {
            if (name == "Console") {
                auto *console_window = dynamic_cast<ConsoleWindow *>(window.get());
                console_window->OnLog(level, message);
            }
        }
    }

    /// @brief Handles window resize events for the editor GUI
    /// @param event The SDL event to handle
    void EditorGUI::OnWindowResize(SDL_Event &event) {
        ImGuiIO &io = ImGui::GetIO();
        io.DisplaySize = ImVec2((float)event.window.data1, (float)event.window.data2);
    }

    /// @brief Handles SDL events for the editor GUI
    /// @param event The SDL event to handle
    void EditorGUI::OnEvent(SDL_Event &event) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        m_is_focused = ImGui::IsWindowFocused(ImGuiFocusedFlags_AnyWindow);

        // Handle editor events only when the application is paused or stopped to avoid interfering with gameplay
        if (g_app.GetAppStateManager().GetState() == Application::Managers::ApplicationState::Paused ||
            g_app.GetAppStateManager().GetState() == Application::Managers::ApplicationState::Stopped) {
            // Check for Ctrl+s to save the project
            if (g_app.GetInputEventManager().GetKeysPressed().count(SDLK_LCTRL) > 0 &&
                g_app.GetInputEventManager().GetKeysPressed().count(SDLK_S) > 0) {
                m_project_manager->SaveProject();
            }
        }
    }

    void EditorGUI::OnUpdate() { MoveCamera(100.0f); }

    /// @brief Renders the editor GUI
    void EditorGUI::OnRender() {
        // RenderCameraViewports();
        RenderImGui();
    }

    /// @brief Renders all registered windows in the editor GUI
    void EditorGUI::RenderWindows() {
        for (auto &[name, window] : m_windows) {
            if (window->m_open) {
                window->RenderWindow();
            }
        }
    }

    /// @brief Renders the ImGui interface for the editor GUI
    void EditorGUI::RenderImGui() {
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        SetupDefaultDockingLayout();

        ImGui::DockSpaceOverViewport(ImGui::GetMainViewport()->ID, nullptr, ImGuiDockNodeFlags_PassthruCentralNode);

        m_menu->Render();
        m_control_bar->Render();
        RenderWindows();

        // Rendering
        ImGui::Render();
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), g_app.GetRenderer());
    }

    /// @brief Sets up the default docking layout for the editor GUI using ImGui's docking system.
    /// TODO: Finish this implementation to create a default docking layout for the editor windows.
    void EditorGUI::SetupDefaultDockingLayout() {
        // ImGuiID dockspace_id = ImGui::GetID("Default Dockspace");
        // ImGuiViewport* viewport = ImGui::GetMainViewport();

        // // Create default dockspace settings
        // if (ImGui::DockBuilderGetNode(dockspace_id) == nullptr)
        // {
        //     ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
        //     ImGui::DockBuilderSetNodeSize(dockspace_id, viewport->Size);
        //     ImGuiID dock_id_left = 0;
        //     ImGuiID dock_id_main = dockspace_id;
        //     ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Left, 0.20f, &dock_id_left, &dock_id_main);
        //     ImGuiID dock_id_left_top = 0;
        //     ImGuiID dock_id_left_bottom = 0;
        //     ImGui::DockBuilderSplitNode(dock_id_left, ImGuiDir_Down, 0.50f, &dock_id_left_top, &dock_id_left_bottom);
        //     ImGui::DockBuilderDockWindow(m_windows[0]->m_name.c_str(), dock_id_main);
        //     ImGui::DockBuilderDockWindow(m_windows[1]->m_name.c_str(), dock_id_left_top);
        //     ImGui::DockBuilderDockWindow(m_windows[2]->m_name.c_str(), dock_id_left_bottom);
        //     ImGui::DockBuilderFinish(dockspace_id);
        // }
    }

    /// @brief Renders the viewports of all active cameras in the editor GUI, drawing their viewports as rectangles on
    /// the screen.
    void EditorGUI::RenderCameraViewports() {
        SDL_SetRenderDrawColor(g_app.GetRenderer(), 255, 255, 255, 255);

        std::vector<EntityID> camera_entities = g_app.GetCameraManager().GetAllActiveCameras();
        int screen_width, screen_height;
        SDL_GetRenderOutputSize(g_app.GetRenderer(), &screen_width, &screen_height);

        for (auto &camera_entity : camera_entities) {
            auto &camera = g_ecs.GetComponent<Camera>(camera_entity);
            auto &camera_transform = g_ecs.GetComponent<Transform2D>(camera_entity);
            SDL_FRect viewport =
                SDL_FRect{camera.m_viewport_position.x +
                              g_app.GetCameraManager()
                                  .CalculateScreenPosition(camera, GetEditorCameraTransform(), camera_transform)
                                  .x,
                          camera.m_viewport_position.y +
                              g_app.GetCameraManager()
                                  .CalculateScreenPosition(camera, GetEditorCameraTransform(), camera_transform)
                                  .y,
                          camera.m_viewport_size.x * screen_width, camera.m_viewport_size.y * screen_height};
            SDL_RenderRect(g_app.GetRenderer(), &viewport);
        }
    }

    /// @brief Moves the editor camera based on keyboard input, mouse dragging, and mouse wheel zoom.
    /// @param speed The speed at which the camera moves in units per second.
    void EditorGUI::MoveCamera(float speed) {
        if (m_is_focused) {
            return;
        }

        Transform2D &editor_camera_transform = g_app.GetEditorGUI().GetEditorCameraTransform();
        Camera &editor_camera = g_app.GetEditorGUI().GetEditorCamera();
        auto keys_pressed = g_app.GetInputEventManager().GetKeysPressed();

        // Keyboard input
        if (keys_pressed.size() > 0) {
            float distance = speed * g_app.GetDeltaTime();

            if (keys_pressed.find(SDLK_LEFT) != keys_pressed.end()) {
                editor_camera_transform.m_local_position.x -= distance;
            }

            if (keys_pressed.find(SDLK_RIGHT) != keys_pressed.end()) {
                editor_camera_transform.m_local_position.x += distance;
            }

            if (keys_pressed.find(SDLK_UP) != keys_pressed.end()) {
                editor_camera_transform.m_local_position.y -= distance;
            }

            if (keys_pressed.find(SDLK_DOWN) != keys_pressed.end()) {
                editor_camera_transform.m_local_position.y += distance;
            }
        }

        // Mouse drag input
        auto mouse_position = g_app.GetInputEventManager().GetMousePosition();
        auto mouse_buttons = g_app.GetInputEventManager().GetMouseButtonsPressed();

        bool left_button_pressed = mouse_buttons.find(SDL_BUTTON_LEFT) != mouse_buttons.end();

        if (left_button_pressed) {
            if (!m_is_dragging) {
                // Start dragging
                m_is_dragging = true;
                m_last_mouse_position = mouse_position;
            }
            else {
                // Continue dragging - calculate delta and move camera
                glm::vec2 delta = mouse_position - m_last_mouse_position;
                editor_camera_transform.m_local_position.x -= delta.x;
                editor_camera_transform.m_local_position.y -= delta.y;
                m_last_mouse_position = mouse_position;
            }
        }
        else {
            // Stop dragging
            m_is_dragging = false;
        }

        // Mouse wheel zoom
        float wheel_delta = g_app.GetInputEventManager().GetMouseWheelDelta();
        if (wheel_delta != 0.0f) {
            const float zoom_speed = 0.1f;
            float zoom_factor = 1.0f + (wheel_delta * zoom_speed);
            editor_camera.m_zoom *= zoom_factor;

            // Clamp zoom to reasonable bounds
            editor_camera.m_zoom = std::max(0.1f, std::min(10.0f, editor_camera.m_zoom));
        }
    }
} // namespace HBE::Editor