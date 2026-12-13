add_library(AnalemmaEngine_Managers STATIC
    audio_manager.cpp
    camera_manager.cpp
    component_manager.cpp
    ecs_manager.cpp
    entity_manager.cpp
    input_event_manager.cpp
    logging_manager.cpp
    module_manager.cpp
    render_manager.cpp
    scene_manager.cpp
    serialization_manager.cpp
    state_manager.cpp
    system_manager.cpp
    transform_manager.cpp
)

target_include_directories(AnalemmaEngine_Managers PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${sdl3_SOURCE_DIR}/include
    ${sdl3_mixer_SOURCE_DIR}/include
    ${sdl3_image_SOURCE_DIR}/include
    ${sdl3_ttf_SOURCE_DIR}/include
    ${glm_SOURCE_DIR}
    ${yaml_cpp_SOURCE_DIR}/include
)

target_link_libraries(AnalemmaEngine_Managers PUBLIC
    AnalemmaEngine_Serializers
    AnalemmaEngine_Systems
    AnalemmaEngine_Components
    AnalemmaEngine_Utilities
    SDL3::SDL3
    SDL3_mixer::SDL3_mixer
    SDL3_image::SDL3_image
    SDL3_ttf::SDL3_ttf
    yaml-cpp::yaml-cpp
    glm::glm
)