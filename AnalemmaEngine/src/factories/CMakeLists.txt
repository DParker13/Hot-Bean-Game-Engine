add_library(AnalemmaEngine_Factories STATIC
    component_factory.cpp
    system_factory.cpp
)

target_link_libraries(AnalemmaEngine_Factories PUBLIC
    AnalemmaEngine_Application
    AnalemmaEngine_Components
    AnalemmaEngine_Systems
)