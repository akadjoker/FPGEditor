#include "SpriteListPanel.hpp"
#include "../Editor.hpp"

#include "imgui.h"

namespace
{
    constexpr ImGuiWindowFlags kFixedFlags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;
}

void SpriteListPanel::OnImGui()
{
    ImGui::Begin(m_name, nullptr, kFixedFlags);

    FpgDocument& doc = m_editor->Document();

    if (ImGui::Button("+ Add sprite"))
    {
        m_open_add_popup = true;
        ImGui::OpenPopup("AddSpritePopup");
    }

    if (ImGui::BeginPopup("AddSpritePopup"))
    {
        ImGui::InputInt("Width", &m_new_width);
        ImGui::InputInt("Height", &m_new_height);
        m_new_width = m_new_width < 1 ? 1 : m_new_width;
        m_new_height = m_new_height < 1 ? 1 : m_new_height;

        if (ImGui::Button("Create"))
        {
            const int32_t code = doc.NextFreeCode();
            if (code >= 0)
            {
                FpgSprite sprite;
                sprite.code = code;
                sprite.name = "sprite_" + std::to_string(code);
                sprite.width = m_new_width;
                sprite.height = m_new_height;
                // Index 0 = fully transparent (DIV's convention), so a
                // fresh sprite starts blank rather than a solid block.
                sprite.pixels.assign(static_cast<size_t>(m_new_width) * m_new_height, 0);
                sprite.points.push_back(FpgPoint{m_new_width / 2, m_new_height / 2}); // pivot

                doc.AddSprite(std::move(sprite));
                m_editor->RebuildPreviews();
                m_editor->SelectSprite(code);
            }
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel"))
        {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    ImGui::Separator();

    ImGui::BeginChild("SpriteListScroll");
    int32_t code_to_delete = -1;

    for (const FpgSprite& sprite : doc.sprites)
    {
        ImGui::PushID(sprite.code);
        const bool selected = (sprite.code == m_editor->SelectedCode());
        const std::string label = std::to_string(sprite.code) + ": " + (sprite.name.empty() ? "(unnamed)" : sprite.name);

        if (ImGui::Selectable(label.c_str(), selected))
        {
            m_editor->SelectSprite(sprite.code);
        }

        if (ImGui::BeginPopupContextItem("SpriteContextMenu"))
        {
            if (ImGui::MenuItem("Delete"))
            {
                code_to_delete = sprite.code;
            }
            ImGui::EndPopup();
        }

        ImGui::PopID();
    }
    ImGui::EndChild();

    if (code_to_delete >= 0)
    {
        doc.RemoveByCode(code_to_delete);
        if (m_editor->SelectedCode() == code_to_delete)
        {
            m_editor->SelectSprite(-1);
        }
        m_editor->RebuildPreviews();
    }

    ImGui::End();
}
