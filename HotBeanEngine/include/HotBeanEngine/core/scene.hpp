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

#include <filesystem>
#include <memory>
#include <vector>

#include <HotBeanEngine/core/iserializable.hpp>

namespace HBE::Core {
    /**
     * @brief Base class for scenes that handle entities and components.
     * Stores scene identity (name/path), provides lifecycle hooks, and default
     * serialization. Instantiable directly for purely data-driven (YAML) scenes;
     */
    struct Scene : public ISerializable {
        std::string m_name;
        std::filesystem::path m_scene_path;
        std::vector<std::filesystem::path> m_scene_file_paths;

        Scene() = default;
        Scene(std::string name, std::filesystem::path scene_path) : m_name(name), m_scene_path(scene_path) {}
        virtual ~Scene() = default;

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

            m_scene_path = in.GetSourcePath();
        }
    };
} // namespace HBE::Core