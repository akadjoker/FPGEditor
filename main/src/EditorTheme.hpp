#pragma once

// VSCode-dark-ish color theme. Kept out of main.cpp (setup/teardown only)
// and out of Editor.cpp (not per-frame logic) - its own small concern,
// same reasoning as razor3d/editor/src/EditorTheme.hpp.

#include "imgui.h"

inline void ApplyEditorTheme()
{
    ImVec4* c = ImGui::GetStyle().Colors;
    c[ImGuiCol_Text] = ImVec4(0.86f, 0.86f, 0.86f, 1.00f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    c[ImGuiCol_WindowBg] = ImVec4(0.117f, 0.117f, 0.180f, 1.00f);  // #1e1e2e-ish
    c[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    c[ImGuiCol_PopupBg] = ImVec4(0.13f, 0.13f, 0.17f, 0.98f);
    c[ImGuiCol_Border] = ImVec4(0.24f, 0.24f, 0.28f, 0.50f);
    c[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    c[ImGuiCol_FrameBg] = ImVec4(0.16f, 0.16f, 0.21f, 1.00f);
    c[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.27f, 1.00f);
    c[ImGuiCol_FrameBgActive] = ImVec4(0.22f, 0.22f, 0.29f, 1.00f);
    c[ImGuiCol_TitleBg] = ImVec4(0.09f, 0.09f, 0.13f, 1.00f);
    c[ImGuiCol_TitleBgActive] = ImVec4(0.11f, 0.11f, 0.16f, 1.00f);
    c[ImGuiCol_TitleBgCollapsed] = ImVec4(0.09f, 0.09f, 0.13f, 1.00f);
    c[ImGuiCol_MenuBarBg] = ImVec4(0.09f, 0.09f, 0.13f, 1.00f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0.09f, 0.09f, 0.13f, 0.60f);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(0.30f, 0.30f, 0.36f, 1.00f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38f, 0.38f, 0.45f, 1.00f);
    c[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.46f, 0.46f, 0.54f, 1.00f);
    c[ImGuiCol_CheckMark] = ImVec4(0.35f, 0.62f, 0.96f, 1.00f);
    c[ImGuiCol_SliderGrab] = ImVec4(0.35f, 0.62f, 0.96f, 0.80f);
    c[ImGuiCol_SliderGrabActive] = ImVec4(0.35f, 0.62f, 0.96f, 1.00f);
    c[ImGuiCol_Button] = ImVec4(0.20f, 0.20f, 0.27f, 1.00f);
    c[ImGuiCol_ButtonHovered] = ImVec4(0.27f, 0.27f, 0.36f, 1.00f);
    c[ImGuiCol_ButtonActive] = ImVec4(0.35f, 0.62f, 0.96f, 0.80f);
    c[ImGuiCol_Header] = ImVec4(0.20f, 0.20f, 0.27f, 1.00f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.27f, 0.27f, 0.36f, 1.00f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.35f, 0.62f, 0.96f, 0.60f);
    c[ImGuiCol_Separator] = ImVec4(0.24f, 0.24f, 0.28f, 0.60f);
    c[ImGuiCol_SeparatorHovered] = ImVec4(0.35f, 0.62f, 0.96f, 0.60f);
    c[ImGuiCol_SeparatorActive] = ImVec4(0.35f, 0.62f, 0.96f, 1.00f);
    c[ImGuiCol_ResizeGrip] = ImVec4(0.24f, 0.24f, 0.28f, 0.40f);
    c[ImGuiCol_ResizeGripHovered] = ImVec4(0.35f, 0.62f, 0.96f, 0.60f);
    c[ImGuiCol_ResizeGripActive] = ImVec4(0.35f, 0.62f, 0.96f, 1.00f);
    c[ImGuiCol_Tab] = ImVec4(0.11f, 0.11f, 0.16f, 1.00f);
    c[ImGuiCol_TabHovered] = ImVec4(0.27f, 0.27f, 0.36f, 1.00f);
    c[ImGuiCol_TabActive] = ImVec4(0.20f, 0.20f, 0.27f, 1.00f);
    c[ImGuiCol_TabUnfocused] = ImVec4(0.09f, 0.09f, 0.13f, 1.00f);
    c[ImGuiCol_TabUnfocusedActive] = ImVec4(0.14f, 0.14f, 0.19f, 1.00f);
    c[ImGuiCol_PlotLines] = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
    c[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    c[ImGuiCol_TableHeaderBg] = ImVec4(0.14f, 0.14f, 0.19f, 1.00f);
    c[ImGuiCol_TableBorderStrong] = ImVec4(0.24f, 0.24f, 0.28f, 1.00f);
    c[ImGuiCol_TableBorderLight] = ImVec4(0.20f, 0.20f, 0.24f, 1.00f);
    c[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.03f);
    c[ImGuiCol_TextSelectedBg] = ImVec4(0.35f, 0.62f, 0.96f, 0.35f);
    c[ImGuiCol_DragDropTarget] = ImVec4(0.35f, 0.62f, 0.96f, 1.00f);
    c[ImGuiCol_NavHighlight] = ImVec4(0.35f, 0.62f, 0.96f, 1.00f);
    c[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
    c[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
    c[ImGuiCol_ModalWindowDimBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.45f);

    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 4.0f;
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;
    style.TabRounding = 3.0f;
    style.PopupRounding = 3.0f;
    style.ScrollbarRounding = 4.0f;
    style.WindowPadding = ImVec2(8.0f, 8.0f);
    style.FramePadding = ImVec2(6.0f, 4.0f);
    style.ItemSpacing = ImVec2(6.0f, 6.0f);
    style.IndentSpacing = 14.0f;
}
