include_directories(${PROJECT_SOURCE_DIR}/include)

add_subdirectory(application)
add_subdirectory(components)
# TODO: Separate imgui from components to get this working
# if(GAME_RELEASE_BUILD)
#     add_subdirectory(editor)
# endif()
add_subdirectory(editor)
add_subdirectory(factories)
add_subdirectory(serializers)
add_subdirectory(systems)
add_subdirectory(utilities)

add_executable(${PROJECT_NAME} main.cpp)
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "${EXECUTABLE_NAME}")

# Export the executable's symbols so runtime-loaded game modules can resolve engine symbols
set_target_properties(${PROJECT_NAME} PROPERTIES ENABLE_EXPORTS ON)

# Copy assets to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/AnalemmaEngine/assets"
        "${CMAKE_BINARY_DIR}/AnalemmaEngine/assets"
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    AnalemmaEngine_Application
    AnalemmaEngine_Factories
)