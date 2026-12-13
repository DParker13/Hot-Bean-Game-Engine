add_library(AnalemmaEngine_Serializers STATIC
    yaml/yaml_entity_serializer.cpp
    yaml/yaml_serializer.cpp
    yaml/yaml_serialization_reader.cpp
    yaml/yaml_serialization_writer.cpp
    binary/binary_serializer.cpp
    binary/binary_entity_serializer.cpp
    binary/binary_serialization_reader.cpp
    binary/binary_serialization_writer.cpp
)

target_link_libraries(AnalemmaEngine_Serializers PUBLIC
    AnalemmaEngine_Application
)