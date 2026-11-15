#pragma once

#include <HotBeanEngine/application/application.hpp>

struct TestSystem : public HBE::Core::GameSystemBase<> {
    DEFINE_NAME("TestSystem");
    TestSystem() = default;
};