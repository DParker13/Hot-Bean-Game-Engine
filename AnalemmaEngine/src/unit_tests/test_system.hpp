#pragma once

#include <AnalemmaEngine/application/application.hpp>

struct TestSystem : public AE::Core::GameSystemBase<> {
    DEFINE_NAME("TestSystem");
    TestSystem() = default;
};