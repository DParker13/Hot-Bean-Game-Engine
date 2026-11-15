add_library(HotBeanEngine_Application STATIC
    application.cpp
)

# The cyclic engine libraries need three archive scans to resolve editor dependencies.
# TODO: Remove this eventually
set_target_properties(HotBeanEngine_Application PROPERTIES LINK_INTERFACE_MULTIPLICITY 3)

target_compile_definitions(HotBeanEngine_Application PRIVATE
    GAME_RELEASE_BUILD=$<BOOL:${GAME_RELEASE_BUILD}>
)

add_subdirectory(managers)

target_link_libraries(HotBeanEngine_Application PUBLIC
    HotBeanEngine_Managers
    HotBeanEngine_Components
    HotBeanEngine_Editor
)

# TODO: Separate imgui from components to get this working
# if(GAME_RELEASE_BUILD)
#     target_link_libraries(HotBeanEngine_Application PUBLIC
#         HotBeanEngine_Editor
#     )
# endif()