/**
 * @file project.hpp
 * @author Daniel Parker (DParker13)
 * @brief Managing project data and state.
 * @version 0.1
 * @date 2026-03-25
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma once

#include <HotBeanEngine/core/config.hpp>
#include <HotBeanEngine/core/iserializable.hpp>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace HBE::Core {
    class Project : public ISerializable {
    public:
        std::string m_name = "New Project";
        float m_version = VERSION;
        std::string m_file_name = "new_project.yaml";
        std::filesystem::path m_directory = std::filesystem::current_path();
        std::filesystem::path m_module; /// Game module (shared library), relative to m_directory or absolute
        std::vector<std::filesystem::path>
            m_sources; /// Module source files (hpp/cpp), relative to m_directory or absolute

        void Serialize(ISerializationWriter &out) const override {
            out.BeginSection("Project");
            out.Write("name", m_name);
            out.Write("version", m_version);
            out.Write("directory", m_directory);
            out.EndSection();

            if (!m_sources.empty()) {
                auto project_directory = m_directory.lexically_normal();
                if (project_directory.is_relative()) {
                    project_directory = std::filesystem::absolute(project_directory).lexically_normal();
                }

                std::vector<std::filesystem::path> relative_sources;
                relative_sources.reserve(m_sources.size());
                for (const auto &source : m_sources) {
                    if (source.is_relative()) {
                        relative_sources.push_back(source.lexically_normal());
                        continue;
                    }

                    const auto relative_source = source.lexically_normal().lexically_relative(project_directory);
                    relative_sources.push_back(relative_source.empty() ? source : relative_source);
                }
                out.Write("Sources", relative_sources);
            }
        }

        void Deserialize(ISerializationReader &in) override {
            in.BeginSection("Project");
            in.Read("name", m_name);
            in.Read("version", m_version);
            in.Read("directory", m_directory);
            in.EndSection();

            m_sources.clear();
            if (in.Has("Sources")) {
                in.Read("Sources", m_sources);
            }
        }
    };
} // namespace HBE::Core