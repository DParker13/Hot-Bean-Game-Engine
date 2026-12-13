#include <HotBeanEngine/serializers/binary/binary_serializer.hpp>
#include <catch2/catch_all.hpp>

#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace {
    struct TestObject : HBE::Core::ISerializable {
        int value = 0;

        void Serialize(HBE::Core::ISerializationWriter &writer) const override { writer.Write("value", value); }
        void Deserialize(HBE::Core::ISerializationReader &reader) override { reader.Read("value", value); }
    };

    class TemporaryDirectory {
    public:
        TemporaryDirectory() {
            std::random_device random;
            for (int attempt = 0; attempt < 100; ++attempt) {
                auto candidate = std::filesystem::temp_directory_path() /
                                 ("hbe-binary-serializer-test-" + std::to_string(random()));
                if (std::filesystem::create_directory(candidate)) {
                    m_path = std::move(candidate);
                    return;
                }
            }
            throw std::runtime_error("Could not create a unique temporary directory.");
        }

        ~TemporaryDirectory() {
            std::error_code error;
            std::filesystem::remove(m_path / "new.bin", error);
            std::filesystem::remove(m_path, error);
        }

        const std::filesystem::path &Path() const { return m_path; }

    private:
        std::filesystem::path m_path;
    };
} // namespace

TEST_CASE("BinarySerializer: creates a missing file and preserves overwrite behavior") {
    TemporaryDirectory directory;
    const auto path = directory.Path() / "new.bin";
    HBE::Serializers::BinarySerializer serializer;
    TestObject source;
    source.value = 42;

    REQUIRE_FALSE(std::filesystem::exists(path));
    REQUIRE(serializer.Serialize(path, source));
    REQUIRE(std::filesystem::is_regular_file(path));

    TestObject restored;
    REQUIRE(serializer.Deserialize(path, restored));
    REQUIRE(restored.value == 42);

    source.value = 7;
    REQUIRE(serializer.Serialize(path, source));
    REQUIRE(serializer.Deserialize(path, restored));
    REQUIRE(restored.value == 7);
}

TEST_CASE("BinarySerializer: reports failed file operations") {
    TemporaryDirectory directory;
    HBE::Serializers::BinarySerializer serializer;
    TestObject object;

    REQUIRE_FALSE(serializer.Deserialize(directory.Path() / "missing.bin", object));
}
