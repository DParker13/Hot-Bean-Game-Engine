add_library(AnalemmaEngine_Utilities STATIC
    scene_graph.cpp
)

target_link_libraries(AnalemmaEngine_Utilities PUBLIC
    AnalemmaEngine_Application
)