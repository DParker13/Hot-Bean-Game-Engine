/**
 * @file text.cpp
 * @author Daniel Parker (DParker13)
 * @brief Used for storing font, text, and styling.
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/ui/text.hpp>

namespace AE::Components {
    void Text::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Text");
        in.Read("text", m_text);
        in.Read("foreground_color", m_foreground_color);
        in.Read("background_color", m_background_color);
        in.Read("size", m_size);
        in.Read("style", m_style);
        in.Read("wrapping_width", m_wrapping_width);
        in.EndSection();
        MarkDirty();
    }

    void Text::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Text");
        if (!m_text.empty()) {
            out.Write("text", m_text);
        }
        out.Write("foreground_color", m_foreground_color);
        out.Write("background_color", m_background_color);
        out.Write("size", m_size);
        out.Write("style", m_style);
        out.Write("wrapping_width", m_wrapping_width);
        out.EndSection();
    }

} // namespace AE::Components