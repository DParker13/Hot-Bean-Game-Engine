/**
 * @file yaml_serializer.hpp
 * @author Daniel Parker (DParker13)
 * @brief Default serializer. Handles serialization and deserialization of objects using YAML format.
 * @version 0.1
 * @date 2025-10-17
 *
 * @copyright Copyright (c) 2025
 */

#include <AnalemmaEngine/core/iserializable.hpp>
#include <AnalemmaEngine/serializers/yaml/yaml_serialization_reader.hpp>
#include <AnalemmaEngine/serializers/yaml/yaml_serialization_writer.hpp>

#include <AnalemmaEngine/factories/component_factory_base.hpp>

namespace AE::Serializers {
    /**
     * @brief Default scene serializer implementation using YAML
     */
    class YamlSerializer : public Core::ISerializer {
    public:
        YamlSerializer() = default;

        bool Serialize(std::filesystem::path filepath, Core::ISerializable &object, bool append = false) override;
        bool Deserialize(std::filesystem::path filepath, Core::ISerializable &object) override;
    };
} // namespace AE::Serializers