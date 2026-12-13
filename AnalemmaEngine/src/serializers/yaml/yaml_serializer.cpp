/**
 * @file yaml_serializer.cpp
 * @author Daniel Parker (DParker13)
 * @brief YAML-backed implementation of the ISerializer interface.
 * @version 1.0
 * @date 2025-10-11
 *
 * @copyright Copyright (c) 2025
 */

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/serializers/yaml/yaml_serialization_reader.hpp>
#include <AnalemmaEngine/serializers/yaml/yaml_serialization_writer.hpp>
#include <AnalemmaEngine/serializers/yaml/yaml_serializer.hpp>

namespace AE::Serializers {
    using namespace Core;

    bool YamlSerializer::Serialize(std::filesystem::path filepath, Core::ISerializable &object, bool append) {
        if (filepath.empty()) {
            LOG(Core::LoggingType::Error, "Failed to serialize YAML object: filepath is empty.");
            return false;
        }

        try {
            YAML::Emitter out;
            out.SetIndent(2);
            YamlWriter writer(out);

            out << YAML::BeginMap;
            object.Serialize(writer);
            out << YAML::EndMap;

            if (!out.good() || !writer.WriteToFile(filepath, append ? ISerializationWriter::FileWriteMode::Append
                                                                    : ISerializationWriter::FileWriteMode::Overwrite)) {
                LOG(Core::LoggingType::Error, "Failed to write YAML file: " + filepath.string());
                return false;
            }
            return true;
        } catch (const std::exception &e) {
            LOG(Core::LoggingType::Error,
                "Failed to serialize YAML object: " + filepath.string() + " with error: " + e.what());
        } catch (...) {
            LOG(Core::LoggingType::Error, "Failed to serialize YAML object: " + filepath.string());
        }
        return false;
    }

    bool YamlSerializer::Deserialize(std::filesystem::path filepath, Core::ISerializable &object) {
        if (filepath.empty()) {
            LOG(Core::LoggingType::Error, "Failed to deserialize YAML object: filepath is empty.");
            return false;
        }

        try {
            // Parse the YAML data
            YAML::Node in = YAML::LoadFile(filepath.string());
            YamlReader reader(in, filepath);

            // Deserialize the object data into the provided object
            object.Deserialize(reader);
            return true;
        } catch (const std::exception &e) {
            LOG(Core::LoggingType::Error,
                "Failed to deserialize YAML object: " + filepath.string() + " with error: " + e.what());
        } catch (...) {
            LOG(Core::LoggingType::Error, "Failed to deserialize YAML object: " + filepath.string());
        }
        return false;
    }
} // namespace AE::Serializers