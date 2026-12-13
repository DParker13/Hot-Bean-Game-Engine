#pragma once

#include <functional>
#include <typeindex>
#include <unordered_map>

#include <AnalemmaEngine/core/component.hpp>

namespace AE::Editor {
    class ComponentPropertyRenderers {
    public:
        using Renderer = std::function<void(Core::IComponent &, int &)>;

        ComponentPropertyRenderers();

        template <typename T>
        void Register(void (*renderer)(T &, int &)) {
            m_renderers.insert_or_assign(std::type_index(typeid(T)), [renderer](Core::IComponent &component, int &id) {
                renderer(static_cast<T &>(component), id);
            });
        }

        const Renderer *Find(Core::IComponent &component) const {
            auto it = m_renderers.find(std::type_index(typeid(component)));
            return it == m_renderers.end() ? nullptr : &it->second;
        }

    private:
        std::unordered_map<std::type_index, Renderer> m_renderers;
    };
} // namespace AE::Editor
