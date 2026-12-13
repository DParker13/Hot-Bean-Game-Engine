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
#include <AnalemmaEngine/editor/iproperty_renderable.hpp>

namespace AE::Components {

    struct Text : public Core::IComponent, public Core::DirtyFlagBase, public Editor::IPropertyRenderable {
        TTF_Font *m_font = nullptr; /// Pointer to the TTF font object. Can be null if the font has not been loaded.
        SDL_Color m_foreground_color = {255, 255, 255, 255}; /// The color of the text.
        SDL_Color m_background_color = {0, 0, 0, 255};       /// The background color of the text.
        Uint32 m_size = 10;                                  /// The size of the font.
        Uint32 m_style = TTF_STYLE_NORMAL;                   /// The style of the font.
        Uint32 m_wrapping_width = 0;                         /// The wrapping width of the text.
        std::string m_text = "default text";                 /// The text to be rendered.

        DEFINE_NAME("Text");
        Text() = default;
        ~Text() = default;

        void Deserialize(Core::ISerializationReader &in) override;
        void Serialize(Core::ISerializationWriter &out) const override;
        void RenderProperties(int &id) override;
    };
} // namespace AE::Components