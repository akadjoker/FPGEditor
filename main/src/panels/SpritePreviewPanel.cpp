#include "SpritePreviewPanel.hpp"
#include "../Editor.hpp"

#include "imgui.h"

#include <cstdint>

namespace
{
    constexpr ImGuiWindowFlags kFixedFlags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
}

void SpritePreviewPanel::OnImGui()
{
    ImGui::Begin(m_name, nullptr, kFixedFlags);

    FpgSprite* sprite = m_editor->SelectedSprite();
    if (!sprite)
    {
        ImGui::TextDisabled("No sprite selected");
        ImGui::End();
        return;
    }

    ImGui::SliderFloat("Zoom", &m_zoom, 1.0f, 16.0f, "%.1fx");
    ImGui::Text("%dx%d, code %d", sprite->width, sprite->height, sprite->code);
    ImGui::Separator();

    const Texture2D* texture = m_editor->FindPreviewTexture(sprite->code);
    if (!texture)
    {
        ImGui::TextDisabled("(no preview texture)");
        ImGui::End();
        return;
    }

    ImGui::BeginChild("PreviewScroll", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);

    const ImVec2 image_origin = ImGui::GetCursorScreenPos();
    const ImVec2 image_size(sprite->width * m_zoom, sprite->height * m_zoom);
    ImGui::Image(static_cast<ImTextureID>(static_cast<intptr_t>(texture->id)), image_size);

    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    for (size_t i = 0; i < sprite->points.size(); ++i)
    {
        const FpgPoint& p = sprite->points[i];
        if (!p.IsDefined())
        {
            continue;
        }
        const ImVec2 screen_pos(image_origin.x + p.x * m_zoom, image_origin.y + p.y * m_zoom);
        // Point 0 is DIV's pivot convention - draw it distinctly (bigger,
        // different color) from the rest.
        const bool is_pivot = (i == 0);
        const float radius = is_pivot ? 5.0f : 3.5f;
        const ImU32 color = is_pivot ? IM_COL32(255, 210, 60, 255) : IM_COL32(80, 200, 255, 255);
        draw_list->AddCircleFilled(screen_pos, radius, color);
        draw_list->AddCircle(screen_pos, radius, IM_COL32(0, 0, 0, 255), 12, 1.5f);
    }

    ImGui::EndChild();
    ImGui::End();
}
