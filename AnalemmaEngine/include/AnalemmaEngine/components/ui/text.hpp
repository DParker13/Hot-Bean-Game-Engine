/**
 * @file text.hpp
 * @author Daniel Parker (DParker13)
 * @brief Used for storing font, text, and styling.
 * @version 0.1
 * @date 2025-02-23
 *
 * @copyright Copyright (c) 2025
 */

#pragma once

#include <SDL3_ttf/SDL_ttf.h>

#include <AnalemmaEngine/core/component.hpp>
#include <AnalemmaEngine/core/dirty_flag_base.hpp>

namespace AE::Components {

    class Text : public Core::IComponent, public Core::DirtyFlagBase {
    private:
        TTF_Font *m_font = nullptr; /// Pointer to the TTF font object. Can be null if the font has not been loaded.
        SDL_Color m_foreground_color = {255, 255, 255, 255}; /// The color of the text.
        SDL_Color m_background_color = {0, 0, 0, 255};       /// The background color of the text.
        Uint32 m_size = 10;                                  /// The size of the font.
        Uint32 m_style = TTF_STYLE_NORMAL;                   /// The style of the font.
        Uint32 m_wrapping_width = 0;                         /// The wrapping width of the text.
        std::string m_text = "default text";                 /// The text to be rendered.

    public:
        DEFINE_NAME("Text");
        Text() = default;
        ~Text() = default;

        void Deserialize(Core::ISerializationReader &in) override;
        void Serialize(Core::ISerializationWriter &out) const override;

        TTF_Font *GetFont() const { return m_font; }
        SDL_Color GetForegroundColor() const { return m_foreground_color; }
        SDL_Color GetBackgroundColor() const { return m_background_color; }
        Uint32 GetSize() const { return m_size; }
        Uint32 GetStyle() const { return m_style; }
        Uint32 GetWrappingWidth() const { return m_wrapping_width; }
        const std::string &GetText() const { return m_text; }

        void SetFont(TTF_Font *font) {
            m_font = font;
            MarkDirty();
        }
        void SetForegroundColor(const SDL_Color &color) {
            m_foreground_color = color;
            MarkDirty();
        }
        void SetBackgroundColor(const SDL_Color &color) {
            m_background_color = color;
            MarkDirty();
        }
        void SetSize(Uint32 size) {
            m_size = size;
            MarkDirty();
        }
        void SetStyle(Uint32 style) {
            m_style = style;
            MarkDirty();
        }
        void SetWrappingWidth(Uint32 width) {
            m_wrapping_width = width;
            MarkDirty();
        }
        void SetText(const std::string &text) {
            m_text = text;
            MarkDirty();
        }
    };
} // namespace AE::Components