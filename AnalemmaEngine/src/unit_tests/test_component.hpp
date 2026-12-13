#pragma once

#include <AnalemmaEngine/application/application.hpp>

struct TestComponent : public AE::Core::IComponent {
    int m_value = 0;

    DEFINE_NAME("TestComponent")
    TestComponent() = default;
};