/**
 * @file text_system.hpp
 * @author Daniel Parker (DParker13)
 * @brief System for text management
 * @version 0.1
 * @date 2026-03-17
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <unordered_set>

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <AnalemmaEngine/components/miscellaneous/transform_2d.hpp>
#include <AnalemmaEngine/components/rendering/texture.hpp>
#include <AnalemmaEngine/components/ui/text.hpp>
#include <AnalemmaEngine/core/system.hpp>

namespace AE::Systems {
    using Components::Text;
    using Components::Texture;
    using Components::Transform2D;
    using Core::EntityID;

    /**
     * @brief Manages UI elements (Buttons, Checkboxes, etc).
     * Renders element to their texture and handles user interaction.
     */
    class TextSystem : public Core::GameSystemBase<Transform2D, Texture, Text> {
    public:
        DEFINE_NAME("Text System")

    private:
        std::string m_font_path;

    public:
        TTF_Font *m_font = nullptr; // TODO: Find a better way to manage font resources

        TextSystem();
        ~TextSystem();

        // System interface
        void OnStart() override;
        void OnRender() override;

    private:
        void SetupFont();
    };
} // namespace AE::Systems