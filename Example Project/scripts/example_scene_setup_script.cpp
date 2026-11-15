/**
 * @file example_scene_setup_script.cpp
 * @author Daniel Parker (DParker13)
 * @brief Example native script for setting up the example scene.
 * @version 0.1
 * @date 2026-10-30
 *
 * @copyright Copyright (c) 2026
 */

#include "example_scene_setup_script.hpp"

#include <HotBeanEngine/application/game_module.hpp>
#include <HotBeanEngine/components/all_components.hpp>
#include <random>

namespace Scripts {
    using namespace HBE::Components;

    void ExampleSceneSetupScript::OnStart() {
        int floor_entity = g_ecs.CreateEntity();

        Transform2D floor_transform;
        floor_transform.m_local_position = {500, 500};
        floor_transform.m_layer = 0;
        RigidBody floor_rigidbody;
        Collider2D floor_collider;
        floor_collider.m_shape = Collider2D::ColliderShape::Box;
        floor_collider.m_size = {1000, 50.0f};
        Shape floor_shape;
        floor_shape.m_size = floor_collider.m_size;
        floor_shape.m_filled = true;
        Texture floor_texture;
        floor_texture.m_size = floor_collider.m_size;
        Name floor_name;
        floor_name.m_name = "Floor";
        g_ecs.AddComponent<Name>(floor_entity, floor_name);
        g_ecs.AddComponent<Transform2D>(floor_entity, floor_transform);
        g_ecs.AddComponent<RigidBody>(floor_entity, floor_rigidbody);
        g_ecs.AddComponent<Collider2D>(floor_entity, floor_collider);
        g_ecs.AddComponent<Shape>(floor_entity, floor_shape);
        g_ecs.AddComponent<Texture>(floor_entity, floor_texture);

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dist_x(0.0f, 1000);
        std::uniform_real_distribution<> dist_y(0.0f, 500);
        std::uniform_real_distribution<> dist_angle(0.0f, 360.0f);
        std::uniform_int_distribution<> dist_size(5, 30);
        std::uniform_int_distribution<> dist_color(0, 255);

        for (int i = 0; i < 400; i++) {
            int box_entity = g_ecs.CreateEntity();

            Transform2D box_transform;
            box_transform.m_local_position = {dist_x(gen), dist_y(gen)};
            box_transform.m_local_rotation = (float)dist_angle(gen);
            box_transform.m_layer = 10;
            RigidBody box_rigidbody;
            box_rigidbody.m_type = b2_dynamicBody;
            Collider2D box_collider;
            box_collider.m_size = {dist_size(gen), dist_size(gen)};
            Shape box_shape;
            box_shape.m_size = box_collider.m_size;
            box_shape.m_color = {(Uint8)dist_color(gen), (Uint8)dist_color(gen), (Uint8)dist_color(gen), 255};
            Texture box_texture;
            box_texture.m_size = box_collider.m_size;
            g_ecs.AddComponent<Transform2D>(box_entity, box_transform);
            g_ecs.AddComponent<RigidBody>(box_entity, box_rigidbody);
            g_ecs.AddComponent<Collider2D>(box_entity, box_collider);
            g_ecs.AddComponent<Shape>(box_entity, box_shape);
            g_ecs.AddComponent<Texture>(box_entity, box_texture);
        }

        int button_entity = g_ecs.CreateEntity();
        Transform2D button_transform;
        button_transform.m_local_position = {500, 500};
        button_transform.m_layer = 10;
        Interactive interactive;
        Texture button_texture;
        button_texture.m_size = {200.0f, 50.0f};
        Name button_name;
        button_name.m_name = "Test Button";
        Text button_text;
        button_text.m_text = "Hello World!";
        button_text.m_size = 24;
        Script button_script;
        button_script.m_script_name = "ButtonScript";
        g_ecs.AddComponent<Transform2D>(button_entity, button_transform);
        g_ecs.AddComponent<Interactive>(button_entity, interactive);
        g_ecs.AddComponent<Texture>(button_entity, button_texture);
        g_ecs.AddComponent<Name>(button_entity, button_name);
        g_ecs.AddComponent<Text>(button_entity, button_text);
        g_ecs.AddComponent<Script>(button_entity, button_script);
    }
} // namespace Scripts

HBE_REGISTER_SCRIPT_AS(Scripts::ExampleSceneSetupScript, "ExampleSceneSetupScript")
