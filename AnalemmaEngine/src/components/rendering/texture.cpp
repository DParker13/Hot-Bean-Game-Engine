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

namespace AE::Components {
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

} // namespace AE::Components