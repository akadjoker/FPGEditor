#include "SpritePropertiesPanel.hpp"
#include "../Editor.hpp"

#include "imgui.h"

#include <cstring>

namespace
{
    constexpr ImGuiWindowFlags kFixedFlags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

    // ImGui needs a std::string-backed buffer for InputText; sprite.name
    // is only touched on edit, so a small per-call scratch buffer is fine.
    void EditName(FpgSprite& sprite, FpgDocument& doc)
    {
        char buf[32] = {};
        std::strncpy(buf, sprite.name.c_str(), sizeof(buf) - 1);
        if (ImGui::InputText("Name", buf, sizeof(buf)))
        {
            sprite.name = buf;
            doc.IsDirty = true;
        }
    }
}

void SpritePropertiesPanel::OnImGui()
{
    ImGui::Begin(m_name, nullptr, kFixedFlags);

    FpgSprite* sprite = m_editor->SelectedSprite();
    if (!sprite)
    {
        ImGui::TextDisabled("No sprite selected");
        ImGui::End();
        return;
    }

    FpgDocument& doc = m_editor->Document();

    ImGui::Text("Code: %d", sprite->code);
    EditName(*sprite, doc);
    ImGui::Text("Size: %d x %d (fixed - resize by creating a new sprite)", sprite->width, sprite->height);

    ImGui::Separator();
    ImGui::Text("Control points");
    ImGui::TextDisabled("Point 0 is the pivot (DIV convention)");

    int32_t remove_index = -1;
    for (size_t i = 0; i < sprite->points.size(); ++i)
    {
        ImGui::PushID(static_cast<int>(i));
        FpgPoint& p = sprite->points[i];

        int32_t xy[2] = {p.x, p.y};
        ImGui::SetNextItemWidth(120.0f);
        if (ImGui::DragInt2(i == 0 ? "pivot" : "point", xy, 1.0f, -1, 4096))
        {
            p.x = xy[0];
            p.y = xy[1];
            doc.IsDirty = true;
        }

        ImGui::SameLine();
        if (ImGui::SmallButton("x"))
        {
            remove_index = static_cast<int32_t>(i);
        }

        ImGui::PopID();
    }

    if (remove_index >= 0)
    {
        sprite->points.erase(sprite->points.begin() + remove_index);
        doc.IsDirty = true;
    }

    if (ImGui::Button("+ Add point"))
    {
        sprite->points.push_back(FpgPoint{sprite->width / 2, sprite->height / 2});
        doc.IsDirty = true;
    }

    ImGui::End();
}
