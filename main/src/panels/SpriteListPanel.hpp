#pragma once

#include "../EditorPanel.hpp"

#include <cstdint>

// Left column: every sprite in the open FpgDocument, click to select,
// right-click for a Delete context menu, a header button to add a new
// (blank) sprite.
class SpriteListPanel : public EditorPanel
{
public:
    SpriteListPanel(Editor* editor) : EditorPanel("Sprites", editor) {}

    void OnImGui() override;

private:
    int32_t m_new_width = 32;
    int32_t m_new_height = 32;
    bool m_open_add_popup = false;
};
