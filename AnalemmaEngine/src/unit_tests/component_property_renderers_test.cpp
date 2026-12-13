#include "../editor/component_property_renderers.hpp"
#include "test_component.hpp"

#include <AnalemmaEngine/components/all_components.hpp>
#include <catch2/catch_all.hpp>

namespace {
    void RenderTestComponent(TestComponent &component, int &id) {
        component.m_value = ++id;
    }
}

TEST_CASE("Component property renderers: built-in and custom types") {
    AE::Editor::ComponentPropertyRenderers renderers;
    AE::Components::Name name;
    AE::Components::Transform2D transform;
    AE::Components::AudioSource audio;
    TestComponent custom;

    REQUIRE(renderers.Find(name));
    REQUIRE(renderers.Find(transform));
    REQUIRE_FALSE(renderers.Find(audio));
    REQUIRE_FALSE(renderers.Find(custom));

    renderers.Register<TestComponent>(RenderTestComponent);
    const auto *renderer = renderers.Find(custom);
    REQUIRE(renderer);
    int id = 0;
    (*renderer)(custom, id);
    REQUIRE(custom.m_value == 1);
}
