/**
 * @file collision_system.hpp
 * @author Daniel Parker (DParker13)
 * @brief System for 2D collision detection.
 * @version 0.1
 * @date 2025-03-02
 *
 * @copyright Copyright (c) 2025
 */
#pragma once

#include <AnalemmaEngine/components/miscellaneous/transform_2d.hpp>
#include <AnalemmaEngine/components/physics/collider_2d.hpp>
#include <AnalemmaEngine/components/physics/rigidbody.hpp>
#include <AnalemmaEngine/core/system.hpp>

namespace AE::Systems {
    using Components::Collider2D;
    using Components::RigidBody;
    using Components::Transform2D;
    using Core::EntityID;

    /**
     * @brief System for 2D collision detection.
     */
    class CollisionSystem : public Core::GameSystemBase<Transform2D, RigidBody, Collider2D> {
    public:
        DEFINE_NAME("Collision System")

        CollisionSystem() = default;
        ~CollisionSystem() = default;

        void OnUpdate() override;
        void OnEntityAdded(EntityID entity) override;
    };
} // namespace AE::Systems