#include <HotBeanEngine/application/managers/event_manager.hpp>
#include <catch2/catch_all.hpp>

using namespace HBE::Application::Managers;

namespace {
    struct CleanupEvent {
        std::shared_ptr<int> payload;
    };
}

TEST_CASE("EventManager: Clear releases callbacks and queued events") {
    EventManager event_manager;
    auto listener_payload = std::make_shared<int>(1);
    auto event_payload = std::make_shared<int>(2);
    std::weak_ptr<int> listener_lifetime = listener_payload;
    std::weak_ptr<int> event_lifetime = event_payload;
    int dispatch_count = 0;

    auto handle = event_manager.Subscribe<CleanupEvent>(
        [listener_payload, &dispatch_count](const CleanupEvent &) { ++dispatch_count; });
    event_manager.Emit(CleanupEvent{event_payload});
    listener_payload.reset();
    event_payload.reset();

    REQUIRE_FALSE(listener_lifetime.expired());
    REQUIRE_FALSE(event_lifetime.expired());

    event_manager.Clear();

    REQUIRE(listener_lifetime.expired());
    REQUIRE(event_lifetime.expired());
    REQUIRE(event_manager.GetQueuedEventCount() == 0);
    REQUIRE_FALSE(event_manager.IsSubscriptionActive<CleanupEvent>(handle));
    REQUIRE_FALSE(event_manager.Unsubscribe(handle));
    event_manager.DispatchAll();
    REQUIRE(dispatch_count == 0);

    event_manager.Clear();
    auto new_handle = event_manager.Subscribe<CleanupEvent>(
        [&dispatch_count](const CleanupEvent &) { ++dispatch_count; });
    REQUIRE(new_handle.id != handle.id);
    event_manager.Emit(CleanupEvent{});
    event_manager.DispatchAll();
    REQUIRE(dispatch_count == 1);
    REQUIRE(event_manager.Unsubscribe(new_handle));
    event_manager.Clear();
}