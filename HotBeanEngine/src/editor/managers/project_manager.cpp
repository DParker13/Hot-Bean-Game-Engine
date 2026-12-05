/**
 * @file project_manager.cpp
 * @author Daniel Parker (DParker13)
 * @brief Manages project creation, loading, and saving for the editor. Handles project file parsing and serialization.
 * @version 0.1
 * @date 2026-06-20
 *
 * @copyright Copyright (c) 2026
 *
 */

#include <algorithm>
#include <cctype>
#include <set>
#include <yaml-cpp/yaml.h>

#include <HotBeanEngine/application/application.hpp>

#include "../editor_utils.hpp"
#include "module_builder.hpp"
#include "project_manager.hpp"

namespace HBE::Editor::Managers {
    namespace {
        constexpr SDL_DialogFileFilter kProjectFileFilters[] = {
            {"Project Files", "yaml;yml"},
            {"All Files", "*"},
        };

        constexpr SDL_DialogFileFilter kSourceFileFilters[] = {{"Source Files", "cpp;cc;cxx;c;h;hpp;hh;hxx"}};
    } // namespace

    using namespace Core;

    /**
     * @brief Create a new project at the specified path. This is called after the user selects a path in the new
     * project dialog.
     */
    void ProjectManager::CreateNewProject(const Project &project) {
        LOG(LoggingType::INFO, "Creating new project at path: " + (project.m_directory / project.m_file_name).string());
        m_project = project;

        SetupProjectDirectories();
        SaveProject();

        // Update startup project path with newly created project
        g_config.SetStartupProjectPath((m_project.m_directory / m_project.m_file_name).string());
        SaveConfig();
    }

    /**
     * @brief Set up the standard project directory structure under the main project path. This includes creating an
     * "assets" directory with subdirectories for fonts, music, and sprites.
     */
    void ProjectManager::SetupProjectDirectories() {
        LOG(LoggingType::DEBUG, "Setting up project directories under: " + m_project.m_directory.string());
        std::filesystem::create_directories(m_project.m_directory / "assets" / "fonts");
        std::filesystem::create_directories(m_project.m_directory / "assets" / "music");
        std::filesystem::create_directories(m_project.m_directory / "assets" / "sprites");
    }

    /// @brief Load the current project using its stored file path.
    void ProjectManager::LoadProject() {
        if (!m_project.m_name.empty() && !m_project.m_directory.empty()) {
            LoadProject(m_project.m_directory / m_project.m_file_name);
        }
        else {
            LOG(LoggingType::ERROR, "Failed to load project from existing instance");
        }
    }

    /// @brief Load a project from the specified file path.
    /// @param path The file path of the project to load.
    void ProjectManager::LoadProject(std::filesystem::path const &path) {
        LOG(LoggingType::DEBUG, "Loading project: " + path.string());
        try {
            std::shared_ptr<Core::ISerializer> serializer =
                g_app.GetSerializationManager().GetSerializer("BasicSerializer");
            serializer->Deserialize(path, m_project);
            m_project.m_file_name = path.filename();

            // Unload any previously loaded game module and load the new project's module (if declared)
            auto &module_manager = g_app.GetModuleManager();
            module_manager.UnloadModule();
            if (!m_project.m_module.empty() || !m_project.m_sources.empty()) {
                // Compile the module from the project's listed sources (no-op when up to date)
                if (!ModuleBuilder::BuildModule(m_project)) {
                    LOG(LoggingType::ERROR, "Game module build failed for project: " + m_project.m_name);
                }

                std::filesystem::path module_path =
                    m_project.m_module.empty() ? std::filesystem::path("bin/game_module") : m_project.m_module;
                if (module_path.is_relative()) {
                    module_path = m_project.m_directory / module_path;
                }

                if (!module_manager.LoadModule(module_path)) {
                    LOG(LoggingType::ERROR, "Failed to load game module for project: " + m_project.m_name);
                }
            }

            auto &scene_manager = g_app.GetSceneManager();
            scene_manager.RegisterAllScenesInDirectory(m_project.m_directory / "scenes");

            // Update startup project path with newly loaded project
            g_config.SetStartupProjectPath(path);
            SaveConfig();

            LOG(LoggingType::INFO,
                "Successfully loaded project: " + m_project.m_name + "(" + m_project.m_directory.string() + ")");
        } catch (YAML::Exception &) {
            LOG(LoggingType::ERROR,
                "Failed to load project: " + m_project.m_name + "(" + m_project.m_directory.string() + ")");
        }
    }

    /// @brief Open a project by showing a file dialog to select the project file.
    void ProjectManager::OpenProject() {
        ShowFileDialog(g_app.GetWindow(), kProjectFileFilters, static_cast<int>(std::size(kProjectFileFilters)),
                       [this](std::string_view path) { LoadProject(path); });
    }

    /// @brief Save the current project data to the project file.
    void ProjectManager::SaveProject() {
        auto project_serializer = g_app.GetSerializationManager().GetSerializer("BasicSerializer");
        project_serializer->Serialize(m_project.m_directory / m_project.m_file_name, m_project);
    }

    /// @brief Add a new source file to the current project.
    /// @param start_directory Optional directory the file dialog opens in.
    void ProjectManager::AddFile(const std::filesystem::path &start_directory) {
        ShowFileDialog(
            g_app.GetWindow(), kSourceFileFilters, static_cast<int>(std::size(kSourceFileFilters)),
            [this](std::string_view path) {
                           const std::filesystem::path file(path);
                           const auto ext = file.extension();
                           static const std::set<std::filesystem::path> kValidExtensions = {
                               ".cpp", ".cc", ".cxx", ".c", ".h", ".hpp", ".hh", ".hxx"};
                           const bool valid_ext = kValidExtensions.contains(ext);

                           if (!valid_ext || !std::filesystem::is_regular_file(file)) {
                               LOG(LoggingType::WARNING, "Source file is invalid: " + std::string(path));
                               return;
                           }
                           if (std::find(m_project.m_sources.begin(), m_project.m_sources.end(), file) !=
                               m_project.m_sources.end()) {
                               return;
                           }

                           m_project.m_sources.push_back(file);
                           SaveProject();
                       },
            start_directory.string());
    }

    /// @brief Remove a source file from the current project.
    void ProjectManager::RemoveFile(std::filesystem::path file) {
        auto it = std::find(m_project.m_sources.begin(), m_project.m_sources.end(), file);
        if (it != m_project.m_sources.end()) {
            m_project.m_sources.erase(it);
            SaveProject();
        }
    }

    /// @brief Generate a valid project file name based on the given project name.
    /// @param name The name of the project.
    /// @return A string representing the project file name with a ".yaml" extension.
    std::string MakeProjectFileName(std::string_view name) {
        std::string fileName;
        fileName.reserve(name.size());

        bool lastWasUnderscore = true; // Prevent leading underscore.
        for (unsigned char ch : name) {
            if (std::isalnum(ch)) {
                fileName.push_back(static_cast<char>(std::tolower(ch)));
                lastWasUnderscore = false;
            }

            else if (std::isspace(ch) || ch == '-' || ch == '_') {
                if (lastWasUnderscore) {
                    continue;
                }

                fileName.push_back('_');
                lastWasUnderscore = true;
            }
        }

        // Remove trailing underscore if input ended with separators.
        if (!fileName.empty() && fileName.back() == '_') {
            fileName.pop_back();
        }

        if (fileName.empty()) {
            fileName = "project";
        }

        return fileName + ".yaml";
    }
} // namespace HBE::Editor::Managers