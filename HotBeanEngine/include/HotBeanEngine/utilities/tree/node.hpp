/**
 * @file node.hpp
 * @author Daniel Parker (DParker13)
 * @brief Defines a generic tree node that stores an item and child nodes.
 * @version 0.1
 * @date 2026-12-05
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <algorithm>
#include <utility>
#include <vector>

namespace HBE::Utilities {

    /// @brief A node that stores an item and child nodes
    /// @tparam T The type of item stored in the node
    template <typename T>
    class Node {
    private:
        T m_item{};
        std::vector<Node<T>> m_children;

    public:
        Node() = default;
        explicit Node(const T &item) : m_item(item) {}
        explicit Node(T &&item) : m_item(std::move(item)) {}
        ~Node() = default;

        bool operator==(const Node<T> &other) const { return m_item == other.m_item && m_children == other.m_children; }

        bool operator!=(const Node<T> &other) const { return !(*this == other); }

        Node<T> &AddChild(const T &item) { return m_children.emplace_back(item); }

        Node<T> &AddChild(T &&item) { return m_children.emplace_back(std::move(item)); }

        Node<T> &AddChild(const Node<T> &child) { return m_children.emplace_back(child); }

        void AddItem(const T &item) { m_item = item; }

        void RemoveItem(const T &item) {
            if (m_item == item) {
                m_item = T{};
            }
        }

        void RemoveChild(const Node<T> &child) {
            m_children.erase(std::remove(m_children.begin(), m_children.end(), child), m_children.end());
        }

        void ClearItems() { m_item = T{}; }

        void ClearChildren() { m_children.clear(); }

        T &GetItem() { return m_item; }

        const T &GetItem() const { return m_item; }

        std::vector<Node<T>> &GetChildren() { return m_children; }

        const std::vector<Node<T>> &GetChildren() const { return m_children; }
    };
} // namespace HBE::Utilities
