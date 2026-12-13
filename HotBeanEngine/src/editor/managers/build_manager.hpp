#pragma once

#include "project_manager.hpp"

#include <atomic>
#include <thread>

namespace HBE::Editor::Managers {
    class BuildManager {
    private:
        std::shared_ptr<ProjectManager> m_project_manager;
        std::thread m_build_thread;
        std::atomic_bool m_build_in_progress = false;

    public:
        BuildManager(std::shared_ptr<Managers::ProjectManager> project_manager) : m_project_manager(project_manager) {};
        ~BuildManager();

        void BuildProject();
        bool IsBuildInProgress() const;

    private:
        /// @brief Generate binary files for all scenes.
        /// @return false if the output directory cannot be created.
        bool GenerateSceneBinaries();
        std::filesystem::path GetRootDir() const;
        std::filesystem::path GetBuildDir() const;
        void CleanBuildDir();
    };
} // namespace HBE::Editor::Managers