#pragma once

// Same idea as razor3d/editor/src/EditorPanel.hpp: one small base class,
// one file per panel/"stage" under panels/, so the UI doesn't turn into
// one giant main.cpp.
//
// No docking here (see RectPacker.h/AtlasExporter.h's siblings for the
// "why" - vendor/imgui is a non-docking build) - Editor::OnImGui()
// positions each panel with SetNextWindowPos/SetNextWindowSize instead of
// letting the user drag them around.

class Editor;

class EditorPanel
{
public:
    explicit EditorPanel(const char* name, Editor* editor) : m_name(name), m_editor(editor) {}
    virtual ~EditorPanel() = default;

    // Draws this panel's ImGui::Begin/.../End window. Caller
    // (Editor::OnImGui) is expected to have already called
    // SetNextWindowPos/SetNextWindowSize for the fixed layout.
    virtual void OnImGui() = 0;

    const char* name() const { return m_name; }

protected:
    Editor* m_editor;  // owning Editor - panels reach the FpgDocument/selection through this
    const char* m_name;
};
