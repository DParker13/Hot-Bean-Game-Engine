/**
 * @file button_script.hpp
 * @author Daniel Parker (DParker13)
 * @brief Example native script that reacts to button interaction events.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <vector>

#include <AnalemmaEngine/AnalemmaEngine.hpp>

namespace Scripts {
    /**
     * @brief Changes the attached entity's text background color on hover enter/exit and click.
     *
     * Attach via a Script component with script name "ButtonScript".
     */
    class ButtonScript : public AE::Core::ScriptBase {
    private:
        std::vector<AE::Application::Managers::SubscriptionHandle> m_event_subscription_handles;

    public:
        void OnStart() override;
        void OnDestroy() override;
    };
} // namespace Scripts
