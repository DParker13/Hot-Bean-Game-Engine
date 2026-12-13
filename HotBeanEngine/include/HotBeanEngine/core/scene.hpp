/**
 * @file scene.hpp
 * @author Daniel Parker (DParker13)
 * @brief Used to setup and control switching between other initialized scenes.
 * @version 0.1
 * @date 2025-03-24
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <cctype>
#include <filesystem>
#include <memory>
#include <string>
#include <utility>

#include <HotBeanEngine/core/iserializable.hpp>

namespace HBE::Core {
    /// @brief Base class for scenes that handle entities and components. File path are generated from the scene name
    /// and are relative to the "scenes" directory.
    class Scene : public ISerializable {
    private:
        std::string m_name;
        std::string m_file_name;
        std::filesystem::path m_file_directory;

    public:
        /// @brief Constructs a scene with the specified name and file directory.
        /// If file_directory has an extension, it is treated as the scene file path.
        /// @param name The name of the scene.
        /// @param file_directory The directory to store the scene in, or the full scene file path if it has an
        /// extension.
        Scene(std::string name, std::filesystem::path file_directory) : m_name(std::move(name)) {
            if (file_directory.has_extension()) {
                m_file_directory = file_directory.parent_path();
                m_file_name = file_directory.filename().string();
            }
            else {
                m_file_directory = std::move(file_directory);
            }
            if (m_file_name.empty()) {
                m_file_name = GenerateFileName();
            }
        }

        /// @brief Constructs a scene with the default name "New Scene" and the specified file directory.
        /// @param file_directory The directory to store the scene in, or the full scene file path if it has an
        /// extension.
        Scene(std::filesystem::path file_directory) : Scene("New Scene", std::move(file_directory)) {}
        ~Scene() = default;

        void SetName(std::string name) {
            m_name = name;
            m_file_name = GenerateFileName();
        }

        const std::string &GetName() const { return m_name; }
        void SetFileDirectory(std::filesystem::path file_directory) { m_file_directory = std::move(file_directory); }
        std::filesystem::path GetFilePath() const { return m_file_directory / m_file_name; }

        // ISerializable interface
        virtual void Serialize(ISerializationWriter &out) const override {
            out.BeginSection("Scene");
            out.Write("Name", m_name);
            out.EndSection();
        }

        virtual void Deserialize(ISerializationReader &in) override {
            in.BeginSection("Scene");
            in.Read("Name", m_name);
            in.EndSection();

            m_file_name = in.GetSourcePath().filename().string();
            m_file_directory = in.GetSourcePath().parent_path();
        }

    private:
        /// @brief Generates a lowercase filename from the scene name, replacing spaces with underscores.
        /// @return The scene filename with the "_scene.yaml" suffix.
        std::string GenerateFileName() const {
            std::string filename = m_name;
            for (char &character : filename) {
                character =
                    character == ' ' ? '_' : static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
            }
#if GAME_RELEASE_BUILD
            return filename + ".dat";
#else
            return filename + ".yaml";
#endif
        }
    };
} // namespace HBE::Core