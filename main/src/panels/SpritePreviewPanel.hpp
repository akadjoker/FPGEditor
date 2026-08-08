#pragma once

#include "../EditorPanel.hpp"

// Center: the selected sprite, scaled by a zoom factor, with its control
// points overlaid as dots (point 0 - the pivot - drawn distinctly).
class SpritePreviewPanel : public EditorPanel
{
public:
    SpritePreviewPanel(Editor* editor) : EditorPanel("Preview", editor) {}

    void OnImGui() override;

private:
    float m_zoom = 4.0f;
};
