#include <algorithm>
#include <fstream>
#include <stdexcept>

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/serializers/binary/binary_format_constants.hpp>
#include <AnalemmaEngine/serializers/binary/binary_serialization_helpers.hpp>
#include <AnalemmaEngine/serializers/binary/binary_serialization_reader.hpp>
#include <AnalemmaEngine/serializers/binary/binary_serialization_writer.hpp>
#include <AnalemmaEngine/serializers/binary/binary_serializer.hpp>

namespace AE::Serializers {
    bool BinarySerializer::Serialize(std::filesystem::path filepath, Core::ISerializable &object, bool append) {
        if (filepath.empty()) {
            LOG(Core::LoggingType::Error, "Failed to serialize binary file: filepath is empty.");
            return false;
        }

        std::ofstream out(filepath, std::ios::binary);
        if (!out.is_open()) {
            LOG(Core::LoggingType::Error, "Failed to open binary file for write: " + filepath.string());
            return false;
        }

        try {
            BinaryWriter writer;
            object.Serialize(writer);

            out.write(FormatBinary::MAGIC, sizeof(FormatBinary::MAGIC));
            WriteT<uint32_t>(out, FormatBinary::VERSION);
            WriteT<uint32_t>(out, static_cast<uint32_t>(writer.m_fields.size()));
            for (const auto &field : writer.m_fields) {
                WriteField(out, field);
            }
        } catch (const std::exception &e) {
            LOG(Core::LoggingType::Error,
                "Failed to serialize binary file: " + filepath.string() + " with error: " + e.what());
            return false;
        } catch (...) {
            LOG(Core::LoggingType::Error, "Failed to serialize binary file: " + filepath.string());
            return false;
        }

        out.flush();
        if (!out.good()) {
            LOG(Core::LoggingType::Error, "Failed to write binary file: " + filepath.string());
            return false;
        }
        return true;
    }

    bool BinarySerializer::Deserialize(std::filesystem::path filepath, Core::ISerializable &object) {
        if (filepath.empty()) {
            LOG(Core::LoggingType::Error, "Failed to deserialize binary file: filepath is empty.");
            return false;
        }

        std::ifstream in(filepath, std::ios::binary);
        if (!in.is_open()) {
            LOG(Core::LoggingType::Error, "Failed to open binary file for read: " + filepath.string());
            return false;
        }

        try {
            char magic[4]{};
            in.read(magic, sizeof(magic));
            if (!in || !std::equal(std::begin(magic), std::end(magic), FormatBinary::MAGIC)) {
                LOG(Core::LoggingType::Error, "Invalid binary file: " + filepath.string());
                return false;
            }

            const uint32_t version = ReadT<uint32_t>(in);
            if (!in || version != FormatBinary::VERSION) {
                LOG(Core::LoggingType::Error,
                    "Unsupported binary version " + std::to_string(version) + ": " + filepath.string());
                return false;
            }

            const uint32_t field_count = ReadT<uint32_t>(in);
            if (!in) {
                throw std::runtime_error("Unexpected end of binary file.");
            }
            std::vector<BinaryField> fields(field_count);
            for (auto &field : fields) {
                field = ReadField(in);
                if (!in) {
                    throw std::runtime_error("Unexpected end of binary file.");
                }
            }

            BinaryReader reader(std::move(fields), filepath);
            object.Deserialize(reader);
            return true;
        } catch (const std::exception &e) {
            LOG(Core::LoggingType::Error,
                "Failed to deserialize binary file: " + filepath.string() + " with error: " + e.what());
        } catch (...) {
            LOG(Core::LoggingType::Error, "Failed to deserialize binary file: " + filepath.string());
        }
        return false;
    }
} // namespace AE::Serializers