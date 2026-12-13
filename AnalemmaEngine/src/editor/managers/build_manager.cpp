#include "build_manager.hpp"
#include "../helpers/command_runner.hpp"
#include "module_builder.hpp"

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/serializers/binary/binary_entity_serializer.hpp>
#include <AnalemmaEngine/serializers/binary/binary_serializer.hpp>

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>

namespace AE::Editor::Managers {
    BuildManager::~BuildManager() {
        if (m_build_thread.joinable()) {
            m_build_thread.join();
        }
    }

    /// @brief Initiates the build process for the current project.
    /// @note This will generate scene binaries, configure the project, build it, and copy the executable to the project
    /// bin directory.
    void BuildManager::BuildProject() {
        if (m_build_in_progress.exchange(true)) {
            LOG(Core::LoggingType::Warning, "A build is already in progress.");
            return;
        }

        if (!g_app.GetAppStateManager().IsState(Application::Managers::ApplicationState::Stopped)) {
            LOG(Core::LoggingType::Warning, "Cannot build project while the application is running.");
            m_build_in_progress = false;
            return;
        }

        CleanBuildDir();
        ModuleBuilder::BuildModule(m_project_manager->m_project);

        LOG(Core::LoggingType::Info, "Starting build process for project: " + m_project_manager->m_project.m_name);

        // Bake scene data first so the release build has the serialized assets it needs.
        if (!GenerateSceneBinaries()) {
            m_build_in_progress = false;
            return;
        }

        const std::filesystem::path root_dir = GetRootDir();
        const std::string executable_name =
            m_project_manager->m_project.m_name.empty() ? "AnalemmaEngine" : m_project_manager->m_project.m_name;
        const std::string configure_command =
            "cmake --preset release -DEXECUTABLE_NAME=\"" + EscapeForDoubleQuotedShellArg(executable_name) + "\"";

        if (m_build_thread.joinable()) {
            m_build_thread.join();
        }

        m_build_thread = std::thread([this, root_dir, executable_name, configure_command]() {
            // Configure the project with the release preset
            const int configure_result = RunCommandWithLiveOutput(root_dir, configure_command, "Release configure");
            if (configure_result != 0) {
                LOG(Core::LoggingType::Error,
                    "Release configure failed with exit status: " + std::to_string(configure_result));
                m_build_in_progress = false;
                return;
            }

            // Build the project with the release preset
            const int build_result =
                RunCommandWithLiveOutput(root_dir, "cmake --build --preset release", "Release build");
            if (build_result != 0) {
                LOG(Core::LoggingType::Error, "Build process failed with exit status: " + std::to_string(build_result));
                m_build_in_progress = false;
                return;
            }

            LOG(Core::LoggingType::Info, "Build process completed.");
            LOG(Core::LoggingType::Info, "Copying executable to project bin directory.");

#ifdef _WIN32
            const std::filesystem::path build_output =
                root_dir / "build-release" / "AnalemmaEngine" / "src" / (executable_name + ".exe");
#else
            const std::filesystem::path build_output =
                root_dir / "build-release" / "AnalemmaEngine" / "src" / executable_name;
#endif

            if (std::filesystem::exists(build_output) && std::filesystem::is_regular_file(build_output)) {
                std::filesystem::copy_file(build_output, GetBuildDir() / build_output.filename(),
                                           std::filesystem::copy_options::overwrite_existing);
                LOG(Core::LoggingType::Info,
                    "Executable copied to: " + (GetBuildDir() / build_output.filename()).string());
            }
            else {
                LOG(Core::LoggingType::Warning, "Executable not found, skipping copy: " + build_output.string());
            }

            m_build_in_progress = false;
        });
    }

    /// @brief Generates binary files of scene data. Scene order does matter! The topmost scene will be the first scene
    /// the engine loads.
    /// @return True if the binaries are successfully generated
    /// @todo Don't require scenes to be fully loaded in the engine to be exported.
    bool BuildManager::GenerateSceneBinaries() {
        LOG(Core::LoggingType::Info, "Generating binary scenes...");

        auto &scene_manager = g_app.GetSceneManager();
        auto binary_serializer = std::make_shared<Serializers::BinarySerializer>();
        auto binary_entity_serializer = std::make_shared<Serializers::BinaryEntitySerializer>();

        // Save which scene was loaded so we can restore it afterwards.
        auto previous_scene = scene_manager.GetCurrentScene();

        // Ensure the build directory exists before generating scene binaries.
        std::filesystem::path scene_path;
        try {
            scene_path = GetBuildDir() / "scenes";
            std::filesystem::create_directories(scene_path);
        } catch (const std::filesystem::filesystem_error &error) {
            LOG(Core::LoggingType::Error, "Failed to create binary scene directory: " + std::string(error.what()));
            return false;
        }

        int i = 0;
        for (auto &[name, scene] : scene_manager.m_scenes) {
            if (!std::filesystem::exists(scene->GetFilePath())) {
                LOG(Core::LoggingType::Warning, "Scene file not found, skipping: " + scene->GetFilePath().string());
                continue;
            }

            // Load scene into ECS via the registered YAML serializer.
            scene_manager.LoadScene(scene);

            std::string file_name = std::to_string(i) + ".dat";
            binary_serializer->Serialize(scene_path / file_name, *scene);
            binary_entity_serializer->Serialize(scene_path / file_name, *scene, true);

            scene_manager.UnloadScene();

            i++;

            LOG(Core::LoggingType::Info, "Generated: " + (scene_path / file_name).string());
        }

        // Restore the previously loaded scene.
        if (previous_scene) {
            scene_manager.LoadScene(previous_scene);
        }

        LOG(Core::LoggingType::Info, "Binary scene generation complete.");
        return true;
    }

    /// @brief Check if a build is currently in progress.
    /// @return True if a build is in progress, false otherwise.
    bool BuildManager::IsBuildInProgress() const { return m_build_in_progress.load(); }

    /// @brief Get the root directory of the project.
    /// @return The root directory path of the project.
    std::filesystem::path BuildManager::GetRootDir() const {
        return std::filesystem::current_path().parent_path().parent_path().parent_path();
    }

    /// @brief Get the build directory for the project.
    /// @return The build directory path of the project.
    std::filesystem::path BuildManager::GetBuildDir() const {
        std::filesystem::path bin_path = m_project_manager->m_project.m_directory / "bin";

        if (!std::filesystem::exists(bin_path))
            std::filesystem::create_directories(bin_path);

        return bin_path;
    }

    void BuildManager::CleanBuildDir() {
        std::filesystem::path build_dir = GetBuildDir();
        if (std::filesystem::exists(build_dir)) {
            std::filesystem::remove_all(build_dir);
        }
    }
} // namespace AE::Editor::Managers