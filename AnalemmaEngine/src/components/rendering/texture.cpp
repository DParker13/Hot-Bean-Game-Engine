/**
 * @file texture.cpp
 * @author Daniel Parker (DParker13)
 * @brief Texture component. Used for rendering textures.
 * @version 0.1
 * @date 2026-03-15
 *
 * @copyright Copyright (c) 2026
 */

#include <AnalemmaEngine/components/rendering/texture.hpp>

#include <AnalemmaEngine/editor/property_nodes/texture_preview.hpp>
#include <AnalemmaEngine/editor/property_nodes/vec2.hpp>

namespace AE::Components {
    using namespace Editor::PropertyNodes;

    Texture::~Texture() {
        if (m_texture) {
            SDL_DestroyTexture(m_texture);
        }
    }

    void Texture::Serialize(Core::ISerializationWriter &out) const {
        out.BeginSection("Texture");
        out.Write("size", m_size);
        out.EndSection();
    }

    void Texture::Deserialize(Core::ISerializationReader &in) {
        in.BeginSection("Texture");
        in.Read("size", m_size);
        in.EndSection();
    }

    void Texture::RenderProperties(int &id) {
        if (Vec2::RenderProperty(id, "Size", m_size, {0.0f, 0.0f})) {
            MarkDirty();
        }

        TexturePreview::RenderProperty(id, "Texture Preview", m_texture);
    }
} // namespace AE::Components