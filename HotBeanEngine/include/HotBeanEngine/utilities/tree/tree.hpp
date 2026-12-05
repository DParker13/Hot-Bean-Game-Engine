/**
 * @file tree.hpp
 * @author Daniel Parker (DParker13)
 * @brief Defines a generic tree that stores a root node and supports searching for values.
 * @version 0.1
 * @date 2026-12-05
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <HotBeanEngine/utilities/tree/node.hpp>

namespace HBE::Utilities {

    template <typename T>
    class Tree {
    private:
        Node<T> m_root;

    public:
        Tree() = default;
        explicit Tree(const T &root_value) : m_root(root_value) {}
        explicit Tree(T &&root_value) : m_root(std::move(root_value)) {}
        ~Tree() = default;

        Node<T> &GetRoot() { return m_root; }

        const Node<T> &GetRoot() const { return m_root; }

        /// @brief Searches from the top of the tree for the specified item
        /// @param item The item to search for
        /// @return Pointer to the node containing the item, or nullptr if not found
        Node<T> *Find(const T &item) { return Find(m_root, item); }

        const Node<T> *Find(const T &item) const { return Find(m_root, item); }

        /// @brief Searches a node and its descendants for the specified item
        /// @param node The node to search
        /// @param item The item to search for
        /// @return Pointer to the node containing the item, or nullptr if not found
        static Node<T> *Find(Node<T> &node, const T &item) {
            if (node.GetItem() == item) {
                return &node;
            }

            for (auto &child : node.GetChildren()) {
                if (Node<T> *found = Find(child, item)) {
                    return found;
                }
            }

            return nullptr;
        }

        /// @brief Searches a node and its descendants for the specified item
        /// @param node The node to search
        /// @param item The item to search for
        /// @return Pointer to the node containing the item, or nullptr if not found
        static const Node<T> *Find(const Node<T> &node, const T &item) {
            if (node.GetItem() == item) {
                return &node;
            }

            for (const auto &child : node.GetChildren()) {
                if (const Node<T> *found = Find(child, item)) {
                    return found;
                }
            }

            return nullptr;
        }
    };
} // namespace HBE::Utilities
