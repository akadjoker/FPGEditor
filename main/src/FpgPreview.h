#pragma once

// Turns FPG sprite data (palette-index pixels + shared palette) into real
// raylib Images/Textures - the one place that decodes DIV's bpp8 pixel
// format, shared by both the editor's live sprite grid and AtlasExporter's
// PNG output so the two never drift apart.

#include "FpgTypes.h"

#include "raylib.h"

#include <cstdint>
#include <vector>

namespace FpgPreview
{
    // Decodes one sprite through `palette` into a standalone RGBA32 Image
    // the caller owns (UnloadImage() when done). Index 0 is DIV's
    // transparent-color convention, decoded as alpha 0 - matches
    // decodePixelsToImageData's bpp8 branch in divjs's vm/div_formats.js.
    Image SpriteToImage(const FpgSprite& sprite, const FpgPalette& palette);

    struct SpritePreview
    {
        int32_t code = 0;
        Texture2D texture{};   // GPU-resident; UnloadTexture() when done
    };

    // Builds one GPU texture per sprite in `doc`, for an editor grid/list.
    // Rebuild whenever sprites are added/removed/repainted - there's no
    // incremental update here, this is meant for "document changed, redo
    // the thumbnails" not a hot per-frame path.
    std::vector<SpritePreview> BuildPreviews(const FpgDocument& doc);

    void UnloadPreviews(std::vector<SpritePreview>& previews);
}
