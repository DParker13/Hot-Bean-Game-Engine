/**
 * @file checkbox.cpp
 * @author Daniel Parker (DParker13)
 * @brief Checkbox component. Used for storing checkbox state.
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/ui/checkbox.hpp>

namespace AE::Components {
    void Checkbox::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Checkbox");
        in.Read("text", m_text);
        in.Read("foreground_color", m_foreground_color);
        in.Read("background_color", m_background_color);
        in.Read("size", m_size);
        in.Read("style", m_style);
        in.Read("wrapping_width", m_wrapping_width);
        in.EndSection();
    }

    void Checkbox::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Checkbox");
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

    /**
     * Gets the text of the Text component.
     *
     * This function gets the current text being rendered.
     *
     * @return The text being rendered.
     */
    std::string Checkbox::GetString() const { return m_text; }

    /**
     * Gets the C string representation of the text.
     *
     * This function is a convenience function that returns the C string representation of the text.
     * This is the same as calling GetString().c_str().
     *
     * @return A pointer to the C string representation of the text.
     */
    const char *Checkbox::GetChar() const { return m_text.data(); }

} // namespace AE::Components