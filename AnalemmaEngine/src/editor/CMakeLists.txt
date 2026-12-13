# Setup ImGUI
add_library(imgui STATIC
	${imgui_SOURCE_DIR}/imconfig.h
	${imgui_SOURCE_DIR}/imgui.h

	${imgui_SOURCE_DIR}/imgui.cpp
	${imgui_SOURCE_DIR}/imgui_draw.cpp
	${imgui_SOURCE_DIR}/imgui_demo.cpp
	${imgui_SOURCE_DIR}/imgui_tables.cpp
	${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp

	${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
	${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
)

target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
)

target_link_libraries(imgui PUBLIC
    SDL3::SDL3
)

add_library(AnalemmaEngine_Editor STATIC
    component_property_renderers.cpp
    control_bar.cpp
    control_bar.hpp
    editor_gui.cpp
    editor_utils.hpp
    menu.cpp
    menu.hpp

    helpers/command_runner.cpp
    helpers/command_runner.hpp
    
    managers/project_manager.cpp
    managers/project_manager.hpp
    managers/build_manager.cpp
    managers/build_manager.hpp
    managers/module_builder.cpp
    managers/module_builder.hpp

    windows/scene_window.cpp
    windows/scene_window.hpp
    windows/config_window.cpp
    windows/config_window.hpp
    windows/console_window.cpp
    windows/console_window.hpp
    windows/entity_window.cpp
    windows/entity_window.hpp
    windows/layer_window.cpp
    windows/layer_window.hpp
    windows/new_project_window.cpp
    windows/new_project_window.hpp
    windows/project_window.cpp
    windows/project_window.hpp
    windows/property_window.cpp
    windows/property_window.hpp
    windows/source_tree_window.cpp
    windows/source_tree_window.hpp
)

target_link_libraries(AnalemmaEngine_Editor PUBLIC
    imgui
    AnalemmaEngine_Systems
    AnalemmaEngine_Components
    AnalemmaEngine_Serializers
)

# Location of the generated module SDK file used to compile game modules at runtime
# This is generated using cmake/ae_module.cmake.in template
target_compile_definitions(AnalemmaEngine_Editor PRIVATE
    AE_MODULE_SDK_FILE="${CMAKE_BINARY_DIR}/module_sdk/ae_module.cmake"
)