#include "imgui.h"
#include "rlImGui.h"

#include "Editor.hpp"
#include "EditorTheme.hpp"
#include "raylib.h"

int main(int, char**)
{
    // ── Initialize raylib window ──
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_HIGHDPI | FLAG_VSYNC_HINT);
    InitWindow(1400, 860, "FPG Editor");
    SetTargetFPS(60);

    // ── Initialize Dear ImGui ──
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();
    ApplyEditorTheme();

    rlImGuiSetup(true);

    Editor editor;

    // ── Main loop ──
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(Color{18, 18, 24, 255});

        rlImGuiBegin();
        editor.OnImGui();
        rlImGuiEnd();

        EndDrawing();
    }

    // ── Cleanup ──
    rlImGuiShutdown();
    ImGui::DestroyContext();
    CloseWindow();

    return 0;
}
