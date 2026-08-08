#pragma once

#include "../EditorPanel.hpp"

// Right column: the selected sprite's code/name/size (code and size are
// read-only - changing either would desync the sprite from its already
// packed pixel buffer) and its control-point list, with add/remove/move
// (drag int fields) editing.
class SpritePropertiesPanel : public EditorPanel
{
public:
    SpritePropertiesPanel(Editor* editor) : EditorPanel("Properties", editor) {}

    void OnImGui() override;
};
