#include "component_property_renderers.hpp"

#include <AnalemmaEngine/components/all_components.hpp>
#include <AnalemmaEngine/editor/property_nodes/bool.hpp>
#include <AnalemmaEngine/editor/property_nodes/color.hpp>
#include <AnalemmaEngine/editor/property_nodes/enum.hpp>
#include <AnalemmaEngine/editor/property_nodes/float.hpp>
#include <AnalemmaEngine/editor/property_nodes/int.hpp>
#include <AnalemmaEngine/editor/property_nodes/scalar.hpp>
#include <AnalemmaEngine/editor/property_nodes/string.hpp>
#include <AnalemmaEngine/editor/property_nodes/texture_preview.hpp>
#include <AnalemmaEngine/editor/property_nodes/vec2.hpp>

#include <limits>

namespace AE::Editor {
    namespace {
        using namespace Components;
        using namespace PropertyNodes;

        bool RenderTextProperties(int &id, std::string &text, SDL_Color &foreground_color, SDL_Color &background_color,
                                  Uint32 &style, Uint32 &size, Uint32 &wrapping_width) {
            bool changed = false;
            changed |= String::RenderProperty(id, "Text", text);
            changed |= Color::RenderProperty(id, "Foreground Color", foreground_color);
            changed |= Color::RenderProperty(id, "Background Color", background_color);
            changed |= Enum::RenderProperty(id, "Font Style", style,
                                            {{TTF_STYLE_NORMAL, "Normal"},
                                             {TTF_STYLE_BOLD, "Bold"},
                                             {TTF_STYLE_ITALIC, "Italic"},
                                             {TTF_STYLE_UNDERLINE, "Underline"},
                                             {TTF_STYLE_STRIKETHROUGH, "Strikethrough"}});
            changed |= Scalar<Uint32>::RenderProperty(id, "Font Size", ImGuiDataType_U32, size, Uint32{0},
                                                      std::numeric_limits<Uint32>::max());
            changed |= Scalar<Uint32>::RenderProperty(id, "Wrapping Width", ImGuiDataType_U32, wrapping_width,
                                                      Uint32{0}, std::numeric_limits<Uint32>::max());
            return changed;
        }

        void RenderName(Name &c, int &id) { String::RenderProperty(id, "Name", c.m_name, true); }
        void RenderScript(Script &c, int &id) { String::RenderProperty(id, "ScriptBase", c.m_script_name, true); }
        void RenderController(Controller &c, int &id) { Bool::RenderProperty(id, "Controllable", c.controllable); }
        void RenderInteractive(Interactive &, int &) {}

        void RenderCamera(Camera &c, int &id) {
            Bool::RenderProperty(id, "Active", c.m_active);
            Float::RenderProperty(id, "Zoom", c.m_zoom, 0.0f);
            ImGui::Separator();
            ImGui::Text("Viewport");
            Vec2::RenderProperty(id, "Position", c.m_viewport_position, {0.0f, 0.0f}, {1.0f, 1.0f});
            Vec2::RenderProperty(id, "Size", c.m_viewport_size, {0.0f, 0.0f}, {1.0f, 1.0f});
        }

        void RenderTransform(Transform2D &c, int &id) {
            bool changed = false;
            changed |= Scalar<Uint8>::RenderProperty(id, "Layer", ImGuiDataType_U8, c.m_layer, Uint8{0},
                                                     std::numeric_limits<Uint8>::max());
            changed |= Scalar<Sint64>::RenderProperty(id, "Parent", ImGuiDataType_S64, c.m_parent, Sint64{-1},
                                                      std::numeric_limits<Sint64>::max());
            ImGui::Separator();
            changed |= Vec2::RenderProperty(id, "Local Position", c.m_local_position);
            changed |= Float::RenderProperty(id, "Local Rotation", c.m_local_rotation);
            changed |= Vec2::RenderProperty(id, "Local Scale", c.m_local_scale);
            if (changed) {
                c.MarkDirty();
            }
        }

        void RenderCollider(Collider2D &c, int &id) {
            using Shape = Collider2D::ColliderShape;
            Enum::RenderProperty<Shape>(id, "Shape", c.m_shape, {{Shape::Box, "Box"}, {Shape::Circle, "Circle"}});
            Vec2::RenderProperty(id, "Size", c.m_size);
            Bool::RenderProperty(id, "Is Trigger", c.m_is_trigger);
        }

        void RenderRigidBody(RigidBody &c, int &id) {
            Int::RenderProperty(id, "ID", c.m_body_id.index1, INT_MIN, INT_MAX, true);
            Float::RenderProperty(id, "Mass", c.m_mass, 0.0f);
            Enum::RenderProperty<b2BodyType>(
                id, "Type", c.m_type,
                {{b2_staticBody, "Static"}, {b2_kinematicBody, "Kinematic"}, {b2_dynamicBody, "Dynamic"}});
        }

        void RenderShape(Shape &c, int &id) {
            bool changed = false;
            changed |= Bool::RenderProperty(id, "Filled", c.m_filled);
            changed |= Vec2::RenderProperty(id, "Size", c.m_size, {0.0f, 0.0f});
            changed |= Color::RenderProperty(id, "Color", c.m_color);
            if (changed) {
                c.MarkDirty();
            }
        }

        void RenderTexture(Texture &c, int &id) {
            if (Vec2::RenderProperty(id, "Size", c.m_size, {0.0f, 0.0f})) {
                c.MarkDirty();
            }
            TexturePreview::RenderProperty(id, "Texture Preview", c.m_texture);
        }

        void RenderText(Text &c, int &id) {
            auto text = c.GetText();
            auto foreground_color = c.GetForegroundColor();
            auto background_color = c.GetBackgroundColor();
            auto style = c.GetStyle();
            auto size = c.GetSize();
            auto wrapping_width = c.GetWrappingWidth();
            if (RenderTextProperties(id, text, foreground_color, background_color, style, size, wrapping_width)) {
                c.SetText(text);
                c.SetForegroundColor(foreground_color);
                c.SetBackgroundColor(background_color);
                c.SetStyle(style);
                c.SetSize(size);
                c.SetWrappingWidth(wrapping_width);
            }
        }
        void RenderCheckbox(Checkbox &c, int &id) {
            // RenderTextProperties(c, id);
        }
        void RenderSlider(Slider &c, int &id) {
            // RenderTextProperties(c, id);
        }

        void RenderUIRect(UIRect &c, int &id) {
            using Anchor = UIRect::AnchorPreset;
            using Pivot = UIRect::PivotPreset;
            Vec2::RenderProperty(id, "Position", c.m_position, {-10000.0f, -10000.0f}, {10000.0f, 10000.0f});
            Vec2::RenderProperty(id, "Size", c.m_size, {0.0f, 0.0f}, {10000.0f, 10000.0f});
            Enum::RenderProperty<Anchor>(id, "Anchor", c.m_anchor,
                                         {{Anchor::TopLeft, "Top Left"},
                                          {Anchor::TopCenter, "Top Center"},
                                          {Anchor::TopRight, "Top Right"},
                                          {Anchor::CenterLeft, "Center Left"},
                                          {Anchor::Center, "Center"},
                                          {Anchor::CenterRight, "Center Right"},
                                          {Anchor::BottomLeft, "Bottom Left"},
                                          {Anchor::BottomCenter, "Bottom Center"},
                                          {Anchor::BottomRight, "Bottom Right"},
                                          {Anchor::Stretch, "Stretch"}});
            Enum::RenderProperty<Pivot>(id, "Pivot", c.m_pivot,
                                        {{Pivot::TopLeft, "Top Left"},
                                         {Pivot::TopCenter, "Top Center"},
                                         {Pivot::TopRight, "Top Right"},
                                         {Pivot::CenterLeft, "Center Left"},
                                         {Pivot::Center, "Center"},
                                         {Pivot::CenterRight, "Center Right"},
                                         {Pivot::BottomLeft, "Bottom Left"},
                                         {Pivot::BottomCenter, "Bottom Center"},
                                         {Pivot::BottomRight, "Bottom Right"}});
            ImGui::Separator();
            ImGui::Text("Margins");
            Float::RenderProperty(id, "Left", c.m_margin_left, 0.0f);
            Float::RenderProperty(id, "Right", c.m_margin_right, 0.0f);
            Float::RenderProperty(id, "Top", c.m_margin_top, 0.0f);
            Float::RenderProperty(id, "Bottom", c.m_margin_bottom, 0.0f);
        }
    } // namespace

    ComponentPropertyRenderers::ComponentPropertyRenderers() {
        Register<Name>(RenderName);
        Register<Script>(RenderScript);
        Register<Controller>(RenderController);
        Register<Interactive>(RenderInteractive);
        Register<Camera>(RenderCamera);
        Register<Transform2D>(RenderTransform);
        Register<Collider2D>(RenderCollider);
        Register<RigidBody>(RenderRigidBody);
        Register<Shape>(RenderShape);
        Register<Texture>(RenderTexture);
        Register<Text>(RenderText);
        Register<Checkbox>(RenderCheckbox);
        Register<Slider>(RenderSlider);
        Register<UIRect>(RenderUIRect);
    }
} // namespace AE::Editor
