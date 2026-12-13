/**
 * @file scene_window.cpp
 * @author Daniel Parker (DParker13)
 * @brief Implementation of the scene window for browsing and selecting scenes.
 * Displays scenes and allows you to load and manage them.
 * @version 0.1
 * @date 2026-06-13
 *
 * @copyright Copyright (c) 2026
 */

#include "scene_window.hpp"

#include <HotBeanEngine/core/scene.hpp>
#include <misc/cpp/imgui_stdlib.h>

#include "../editor_utils.hpp"

namespace HBE::Editor {
    using namespace Core;

    void SceneWindow::RenderWindow() {
        if (ImGui::Begin(m_name.c_str(), &m_open)) {
            RenderSceneList();

            ImGui::Separator();
            if (ImGui::Button("Add Scene")) {
                AddScene();
            }
            ImGui::SameLine();
            if (ImGui::Button("Open Scene")) {
                OpenScene();
            }
        }
        ImGui::End();
    }

    /// @brief Renders the list of registered scenes and their controls.
    void SceneWindow::RenderSceneList() {
        ImGui::Text("Scenes:");
        if (g_app.GetSceneManager().m_scenes.empty()) {
            return;
        }

        ImGui::Separator();

        for (auto &[name, scene] : g_app.GetSceneManager().m_scenes) {
            ImGui::PushID(name.c_str());
            std::string scene_name = name;
            if (scene == g_app.GetSceneManager().GetCurrentScene()) {
                scene_name += " (Loaded)";
            }

            ImGui::BeginGroup();
            if (ImGui::CollapsingHeader(scene_name.c_str(), ImGuiTreeNodeFlags_Framed)) {
                ImGui::Spacing();
                if (ImGui::Button("Load##")) {
                    g_app.GetSceneManager().LoadScene(scene);
                }
                ImGui::SameLine();
                if (ImGui::Button("Delete##")) {
                    if (scene == g_app.GetSceneManager().GetCurrentScene()) {
                        g_app.GetSceneManager().UnloadScene();
                    }
                    m_delete_scene.push_back(scene);
                }
            }
            ImGui::EndGroup();
            ImGui::PopID();
        }

        // Unregister scenes after the loop to avoid invalidating the scene list while iterating.
        // Delete the scene files from disk.
        if (!m_delete_scene.empty()) {
            for (const auto &scene : m_delete_scene) {
                g_app.GetSceneManager().UnregisterScene(scene);
                std::filesystem::remove(scene->GetFilePath());
            }
            m_delete_scene.clear();
        }
    }

    /// @brief Creates a new scene, registers and serializes it, then saves the project.
    void SceneWindow::AddScene() {
        auto scene = std::make_shared<Core::Scene>(m_project_manager->m_project.m_directory / "scenes");
        g_app.GetSceneManager().RegisterScene(scene);
        g_app.GetSceneManager().SerializeScene(scene);
        m_project_manager->SaveProject();
    }

    /// @brief Opens a file dialog to select and register a scene, then saves the project.
    void SceneWindow::OpenScene() {
        ShowFileDialog(g_app.GetWindow(), kSceneFileFilters, static_cast<int>(std::size(kSceneFileFilters)),
                       [this](std::string_view selected_path) {
                           g_app.GetSceneManager().DeserializeAndRegisterScene(std::filesystem::path(selected_path));
                           m_project_manager->SaveProject();
                       });
    }

    /// @brief Removes a scene from the scene manager, prompting to save if it is currently open.
    /// @param scene The scene to remove.
    void SceneWindow::RemoveScene(std::shared_ptr<Scene> scene) {
        if (g_app.GetSceneManager().GetCurrentScene() == scene) {
            YesNoCancelDialog(g_app.GetWindow(), "Save and Close Scene",
                              "Would you like to save changes before closing?", [this, scene](int response) {
                                  // 0 = Yes, 1 = No, 2 = Cancel
                                  if (response < 2) {
                                      if (response == 0) {
                                          g_app.GetSceneManager().SerializeScene(scene);
                                      }
                                      g_app.GetSceneManager().UnloadScene();
                                      g_app.GetSceneManager().UnregisterScene(scene);
                                  }
                              });
        }
        else {
            g_app.GetSceneManager().UnregisterScene(scene);
        }
    }
} // namespace HBE::Editor