/**
 * @file noop_editor_gui.hpp
 * @brief No-op editor GUI implementation used for runtime/no-editor builds and tests.
 */
#pragma once

#include <HotBeanEngine/editor/editor_gui_base.hpp>

namespace HBE::Editor {
    class NoopEditorGUI : public EditorGUIBase {
    public:
        NoopEditorGUI() = default;
        ~NoopEditorGUI() = default;

        void InitEditorGUI() {}
        void OnApplicationReady() {}
        void OnLog(Core::LoggingType /*level*/, std::string_view /*message*/) {}

        void OnStart() {}
        void OnInit() {}
        void OnPreEvent() {}
        void OnEvent(SDL_Event & /*event*/) {}
        void OnWindowResize(SDL_Event & /*event*/) {}
        void OnUpdate() {}
        void OnRender() {}
        void OnPostRender() {}
    };
} // namespace HBE::Editor
