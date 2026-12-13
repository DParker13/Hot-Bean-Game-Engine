add_library(AnalemmaEngine_Systems STATIC
    input/player_controller_system.cpp
    physics/collision_system.cpp
    physics/physics_system.cpp
    rendering/shape_system.cpp
    scripting/script_system.cpp
    ui/interact_system.cpp
    ui/text_system.cpp
)

target_include_directories(AnalemmaEngine_Systems PUBLIC
    ${box2d_SOURCE_DIR}/include
)

target_link_libraries(AnalemmaEngine_Systems PUBLIC
    AnalemmaEngine_Application
    box2d::box2d
)