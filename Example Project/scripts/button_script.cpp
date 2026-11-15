/**
 * @file button_script.cpp
 * @author Daniel Parker (DParker13)
 * @brief Example native script that reacts to button interaction events.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#include "button_script.hpp"

#include <HotBeanEngine/application/game_module.hpp>
#include <HotBeanEngine/components/ui/text.hpp>

namespace Scripts {
    using namespace HBE::Core;
    using namespace HBE::Application::Events;
    using HBE::Components::Text;

    void ButtonScript::OnStart() {
        EntityID entity = m_entity;

        m_event_subscription_handles.push_back(
            g_app.GetEventManager().Subscribe<OnEnterEvent>([entity](const OnEnterEvent &evt) {
                if (evt.entity_id == entity) {
                    LOG(LoggingType::INFO, "Test Button entered!");
                    auto &text = g_ecs.GetComponent<Text>(entity);
                    text.m_background_color = {255, 255, 255, 255};
                    text.MarkDirty();
                }
            }));
        m_event_subscription_handles.push_back(
            g_app.GetEventManager().Subscribe<OnExitEvent>([entity](const OnExitEvent &evt) {
                if (evt.entity_id == entity) {
                    LOG(LoggingType::INFO, "Test Button exited!");
                    auto &text = g_ecs.GetComponent<Text>(entity);
                    text.m_background_color = {0, 0, 0, 255};
                    text.MarkDirty();
                }
            }));
        m_event_subscription_handles.push_back(
            g_app.GetEventManager().Subscribe<OnClickEvent>([entity](const OnClickEvent &evt) {
                if (evt.entity_id == entity) {
                    LOG(LoggingType::INFO, "Test Button clicked!");
                    auto &text = g_ecs.GetComponent<Text>(entity);
                    text.m_background_color = {255, 0, 0, 255};
                    text.MarkDirty();
                }
            }));
    }

    void ButtonScript::OnDestroy() {
        for (auto &handle : m_event_subscription_handles) {
            g_app.GetEventManager().Unsubscribe(handle);
        }
        m_event_subscription_handles.clear();
    }
} // namespace Scripts

HBE_REGISTER_SCRIPT_AS(Scripts::ButtonScript, "ButtonScript")
