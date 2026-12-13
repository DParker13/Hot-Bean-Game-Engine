/**
 * @file editor_utils.hpp
 * @author Daniel Parker (DParker13)
 * @brief Shared editor utility helpers.
 * @version 0.1
 * @date 2026-04-15
 *
 * @copyright Copyright (c) 2026
 */
#pragma once

#include <HotBeanEngine/application/application.hpp>
#include <HotBeanEngine/application/macros.hpp>
#include <SDL3/SDL_dialog.h>
#include <functional>
#include <imgui.h>
#include <string>

namespace HBE::Editor {

    inline void ApplyTheme() {
        ImGui::StyleColorsDark();

        ImGuiStyle &style = ImGui::GetStyle();
        style.WindowRounding = 9.0f;
        style.ChildRounding = 7.0f;
        style.FrameRounding = 6.0f;
        style.PopupRounding = 7.0f;
        style.ScrollbarRounding = 8.0f;
        style.GrabRounding = 6.0f;
        style.TabRounding = 6.0f;
        style.WindowPadding = ImVec2(10.0f, 8.0f);
        style.FramePadding = ImVec2(10.0f, 6.0f);
        style.ItemSpacing = ImVec2(8.0f, 7.0f);
        style.ItemInnerSpacing = ImVec2(7.0f, 6.0f);
        style.WindowBorderSize = 1.0f;
        style.FrameBorderSize = 0.0f;
        style.TabBorderSize = 0.0f;

        ImVec4 *colors = style.Colors;
        colors[ImGuiCol_Text] = ImVec4(0.94f, 0.95f, 0.97f, 1.00f);
        colors[ImGuiCol_TextDisabled] = ImVec4(0.54f, 0.58f, 0.63f, 1.00f);
        colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.11f, 0.13f, 1.00f);
        colors[ImGuiCol_ChildBg] = ImVec4(0.11f, 0.12f, 0.14f, 1.00f);
        colors[ImGuiCol_PopupBg] = ImVec4(0.12f, 0.13f, 0.16f, 0.98f);
        colors[ImGuiCol_Border] = ImVec4(0.20f, 0.22f, 0.27f, 1.00f);
        colors[ImGuiCol_FrameBg] = ImVec4(0.16f, 0.18f, 0.22f, 1.00f);
        colors[ImGuiCol_FrameBgHovered] = ImVec4(0.21f, 0.24f, 0.30f, 1.00f);
        colors[ImGuiCol_FrameBgActive] = ImVec4(0.17f, 0.34f, 0.47f, 1.00f);
        colors[ImGuiCol_TitleBg] = ImVec4(0.08f, 0.09f, 0.11f, 1.00f);
        colors[ImGuiCol_TitleBgActive] = ImVec4(0.11f, 0.13f, 0.16f, 1.00f);
        colors[ImGuiCol_MenuBarBg] = ImVec4(0.09f, 0.10f, 0.12f, 1.00f);
        colors[ImGuiCol_ScrollbarBg] = ImVec4(0.07f, 0.08f, 0.10f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.26f, 0.29f, 0.34f, 1.00f);
        colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.31f, 0.35f, 0.41f, 1.00f);
        colors[ImGuiCol_CheckMark] = ImVec4(0.34f, 0.82f, 0.78f, 1.00f);
        colors[ImGuiCol_Button] = ImVec4(0.16f, 0.45f, 0.52f, 1.00f);
        colors[ImGuiCol_ButtonHovered] = ImVec4(0.20f, 0.54f, 0.62f, 1.00f);
        colors[ImGuiCol_ButtonActive] = ImVec4(0.14f, 0.40f, 0.46f, 1.00f);
        colors[ImGuiCol_Header] = ImVec4(0.17f, 0.43f, 0.50f, 0.90f);
        colors[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.52f, 0.61f, 0.90f);
        colors[ImGuiCol_HeaderActive] = ImVec4(0.16f, 0.38f, 0.45f, 0.95f);
        colors[ImGuiCol_Separator] = ImVec4(0.24f, 0.27f, 0.33f, 1.00f);
        colors[ImGuiCol_ResizeGrip] = ImVec4(0.24f, 0.48f, 0.56f, 0.35f);
        colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.28f, 0.58f, 0.67f, 0.78f);
        colors[ImGuiCol_ResizeGripActive] = ImVec4(0.20f, 0.46f, 0.54f, 0.95f);
        colors[ImGuiCol_Tab] = ImVec4(0.14f, 0.16f, 0.20f, 1.00f);
        colors[ImGuiCol_TabHovered] = ImVec4(0.24f, 0.56f, 0.64f, 1.00f);
        colors[ImGuiCol_TabSelected] = ImVec4(0.18f, 0.44f, 0.51f, 1.00f);
        colors[ImGuiCol_TabDimmed] = ImVec4(0.11f, 0.12f, 0.15f, 1.00f);
        colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.14f, 0.18f, 0.23f, 1.00f);
        colors[ImGuiCol_DockingPreview] = ImVec4(0.30f, 0.74f, 0.72f, 0.45f);
        colors[ImGuiCol_NavHighlight] = ImVec4(0.32f, 0.80f, 0.76f, 1.00f);
        colors[ImGuiCol_PlotLines] = ImVec4(0.56f, 0.80f, 0.89f, 1.00f);
        colors[ImGuiCol_PlotHistogram] = ImVec4(0.35f, 0.83f, 0.78f, 1.00f);
        colors[ImGuiCol_TableHeaderBg] = ImVec4(0.14f, 0.17f, 0.21f, 1.00f);
        colors[ImGuiCol_TableBorderStrong] = ImVec4(0.22f, 0.25f, 0.31f, 1.00f);
        colors[ImGuiCol_TableBorderLight] = ImVec4(0.18f, 0.20f, 0.25f, 1.00f);
        colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
        colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.03f);
        colors[ImGuiCol_TextSelectedBg] = ImVec4(0.23f, 0.61f, 0.68f, 0.35f);
    }

    constexpr SDL_DialogFileFilter kSceneFileFilters[] = {
        {"Scene Files", "yaml;yml"},
        {"All Files", "*"},
    };

    constexpr SDL_DialogFileFilter kProjectFileFilters[] = {
        {"Project Files", "yaml;yml"},
        {"All Files", "*"},
    };

    /**
     * @brief Generic SDL open-file-dialog callback.
     *
     * Invokes the callable stored in @p userdata with the selected path, then frees it.
     * Always call via ShowFileDialog so ownership is managed correctly.
     *
     * @param userdata Heap-allocated std::function<void(std::string_view)>*.
     * @param filelist Null-terminated list of selected file paths, or nullptr on error.
     * @param filter   Index of the active file filter (unused).
     */
    inline void SDLCALL OnFileDialogResult(void *userdata, const char *const *filelist, int filter) {
        (void)filter;
        auto *callback = static_cast<std::function<void(std::string_view)> *>(userdata);

        if (filelist == nullptr) {
            LOG(HBE::Core::LoggingType::Error, std::string("Failed to open file dialog: ") + SDL_GetError());
        }
        else if (*filelist == nullptr) {
            LOG(HBE::Core::LoggingType::Info, "File selection canceled.");
        }
        else {
            LOG(HBE::Core::LoggingType::Info, std::string("Selected file: ") + filelist[0]);
            (*callback)(filelist[0]);
        }

        delete callback;
    }

    /**
     * @brief Generic SDL open-file-dialog callback.
     *
     * Invokes the callable stored in @p userdata with the selected path, then frees it.
     * Always call via ShowFileDialog so ownership is managed correctly.
     *
     * @param userdata Heap-allocated std::function<void(std::string_view)>*.
     * @param filelist Null-terminated list of selected file paths, or nullptr on error.
     * @param filter   Index of the active file filter (unused).
     */
    inline void SDLCALL OnFolderDialogResult(void *userdata, const char *const *filelist, int filter) {
        (void)filter;
        auto *callback = static_cast<std::function<void(std::string_view)> *>(userdata);

        if (filelist == nullptr) {
            LOG(HBE::Core::LoggingType::Error, std::string("Failed to open file dialog: ") + SDL_GetError());
        }
        else if (*filelist == nullptr) {
            LOG(HBE::Core::LoggingType::Info, "File selection canceled.");
        }
        else {
            LOG(HBE::Core::LoggingType::Info, std::string("Selected file: ") + filelist[0]);
            (*callback)(filelist[0]);
        }

        delete callback;
    }

    /**
     * @brief Opens an SDL file dialog and invokes @p onSelected with the chosen path.
     *
     * @param window    Parent SDL window.
     * @param filters   Pointer to an array of SDL_DialogFileFilter (must outlive the dialog).
     * @param numFilters Number of entries in @p filters.
     * @param onSelected Callable invoked with the selected path on success.
     * @param defaultLocation Optional directory (or file) the dialog should start at.
     */
    inline void ShowFileDialog(SDL_Window *window, const SDL_DialogFileFilter *filters, int numFilters,
                               std::function<void(std::string_view)> onSelected,
                               const std::string &defaultLocation = {}) {
        auto *callback = new std::function<void(std::string_view)>(std::move(onSelected));
        SDL_ShowOpenFileDialog(OnFileDialogResult, callback, window, filters, numFilters,
                               defaultLocation.empty() ? nullptr : defaultLocation.c_str(), false);
    }

    /**
     * @brief Opens an SDL file dialog and invokes @p onSelected with the chosen path.
     *
     * @param window    Parent SDL window.
     * @param onSelected Callable invoked with the selected path on success.
     */
    inline void ShowFolderDialog(SDL_Window *window, std::function<void(std::string_view)> onSelected) {
        auto *callback = new std::function<void(std::string_view)>(std::move(onSelected));
        SDL_ShowOpenFolderDialog(OnFileDialogResult, callback, window, nullptr, false);
    }

    /**
     * @brief Opens an SDL file dialog and invokes @p onSelected with the chosen path.
     *
     * @param window    Parent SDL window.
     * @param onSelected Callable invoked with the selected path on success.
     */
    inline void SaveFileDialog(SDL_Window *window, const SDL_DialogFileFilter *filters, int numFilters,
                               std::function<void(std::string_view)> onSelected) {
        auto *callback = new std::function<void(std::string_view)>(std::move(onSelected));
        SDL_ShowSaveFileDialog(OnFileDialogResult, callback, window, filters, numFilters, nullptr);
    }

    inline void YesNoCancelDialog(SDL_Window *window, const char *title, const char *message,
                                  std::function<void(int)> onSelected) {
        auto *callback = new std::function<void(int)>(std::move(onSelected));
        SDL_MessageBoxData message_box_data{};
        message_box_data.numbuttons = 3;
        message_box_data.buttons = new SDL_MessageBoxButtonData[3]{
            {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 0, "Yes"},
            {0, 1, "No"},
            {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 2, "Cancel"},
        };
        message_box_data.title = title;
        message_box_data.message = message;
        message_box_data.flags = SDL_MESSAGEBOX_INFORMATION;
        SDL_ShowMessageBox(&message_box_data, 0);
    }

    inline void SaveConfig() {
        std::shared_ptr<HBE::Core::ISerializer> serializer =
            g_app.GetSerializationManager().GetSerializer("BasicSerializer");
        if (!serializer->FileExists(HBE::Core::CONFIG_DIRECTORY / HBE::Core::CONFIG_NAME)) {
            LOG(HBE::Core::LoggingType::Warning,
                "Config file could not be found, creating a new one (default settings).");
        }

        serializer->Serialize(HBE::Core::CONFIG_DIRECTORY / HBE::Core::CONFIG_NAME, g_config);
    }

} // namespace HBE::Editor
