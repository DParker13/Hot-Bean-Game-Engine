/**
 * @file text_system.cpp
 * @author Daniel Parker
 * @brief System for text management
 * @version 0.1
 * @date 2026-03-17
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/application/events/interactive_events.hpp>
#include <AnalemmaEngine/components/ui/interactive.hpp>
#include <AnalemmaEngine/components/ui/text.hpp>
#include <AnalemmaEngine/components/ui/ui_rect.hpp>
#include <AnalemmaEngine/systems/ui/text_system.hpp>

namespace AE::Systems {
    using namespace Core;
    using namespace Components;
    using namespace Application::Events;

    TextSystem::TextSystem() {
        // TODO: replace this a proper asset management system for fonts and other resources?
        m_font_path = std::filesystem::current_path().parent_path() / "assets" / "fonts" / "LT_Superior_Mono" /
                      "LTSuperiorMono-Regular.ttf";
    }

    TextSystem::~TextSystem() {
        if (m_font && TTF_WasInit()) {
            TTF_CloseFont(m_font);
        }

        m_font = nullptr;
    }

    void TextSystem::OnStart() { SetupFont(); }

    /**
     * Updates all UI element textures
     */
    void TextSystem::OnRender() {
        for (auto &entity : m_entities) {
            auto &text = g_ecs.GetComponent<Text>(entity);
            auto &texture = g_ecs.GetComponent<Texture>(entity);

            // Initialize font
            if (!text.GetFont()) {
                text.SetFont(m_font);
            }

            // Update text texture if dirty
            if (texture.IsDirty() || text.IsDirty()) {
                SDL_Surface *text_surface = nullptr;

                // Render text to surface
                if (text.GetBackgroundColor().a == 0) {
                    text_surface = TTF_RenderText_Solid_Wrapped(m_font, text.GetText().c_str(), 0,
                                                                text.GetForegroundColor(), text.GetWrappingWidth());
                }
                else {
                    text_surface =
                        TTF_RenderText_LCD_Wrapped(m_font, text.GetText().c_str(), 0, text.GetForegroundColor(),
                                                   text.GetBackgroundColor(), text.GetWrappingWidth());
                }

                if (!text_surface) {
                    LOG(LoggingType::Error, "Couldn't render text: " + std::string(SDL_GetError()));
                    return;
                }

                // Update texture with new surface
                if (text.GetFont() && text.GetText() != "") {
                    texture.m_texture = SDL_CreateTextureFromSurface(g_app.GetRenderer(), text_surface);
                    texture.m_size = {text_surface->w, text_surface->h};
                    SDL_SetTextureBlendMode(texture.m_texture, SDL_BLENDMODE_BLEND);
                    texture.MarkClean();
                    text.MarkClean();
                }

                SDL_DestroySurface(text_surface);
            }
        }
    }

    void TextSystem::SetupFont() {
        m_font = TTF_OpenFont(m_font_path.data(), 10);

        if (!m_font) {
            LOG(LoggingType::Error, "Couldn't load font: " + std::string(SDL_GetError()));
        }
        else {
            TTF_SetFontStyle(m_font, TTF_STYLE_NORMAL);
            TTF_SetFontOutline(m_font, 0);
            TTF_SetFontKerning(m_font, 1);
            TTF_SetFontHinting(m_font, TTF_HINTING_MONO);
        }
    }
} // namespace AE::Systems