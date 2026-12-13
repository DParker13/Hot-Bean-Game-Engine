add_executable(AnalemmaEngine_Managers_Test
    ecs_manager_test.cpp
    component_manager_test.cpp
    system_manager_test.cpp
    entity_manager_test.cpp
    event_manager_test.cpp
    sparse_set_test.cpp
    yaml_serialization_reader_test.cpp
    binary_serializer_test.cpp
    component_property_renderers_test.cpp
)

target_include_directories(AnalemmaEngine_Managers_Test PRIVATE
    ${catch2_SOURCE_DIR}/src
)

target_link_libraries(AnalemmaEngine_Managers_Test PRIVATE
    AnalemmaEngine_Application
    AnalemmaEngine_Serializers
    Catch2::Catch2WithMain
)

if (WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_options(AnalemmaEngine_Managers_Test PRIVATE
        -mwindows
        -static-libstdc++ -static-libgcc
    )
endif()


list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(CTest)
include(Catch)
catch_discover_tests(AnalemmaEngine_Managers_Test)