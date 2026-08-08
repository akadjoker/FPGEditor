#pragma once

// Turns an FpgDocument into one or more atlas PNGs (via RectPacker) plus a
// sidecar file per page describing where each sprite landed - so a game
// can load "atlas_0.png" + "atlas_0.json" and know code 12 is the rect
// at (x,y,w,h), with its FPG control points translated into atlas space.

#include "FpgPreview.h"
#include "FpgTypes.h"
#include "RectPacker.h"

#include "raylib.h"

#include <cstdint>
#include <string>
#include <vector>

namespace AtlasExporter
{
    struct AtlasEntry
    {
        int32_t code = 0;
        std::string name;
        int32_t x = 0;
        int32_t y = 0;
        int32_t width = 0;
        int32_t height = 0;
        std::vector<FpgPoint> points;   // still in the sprite's own local space
    };

    struct AtlasPage
    {
        Image image{};                  // caller owns; UnloadImage() when done
        std::vector<AtlasEntry> entries;
    };

    // Packs every sprite in `doc` into as many pages as needed (see
    // RectPacker::PackPages) and rasterizes each page into a real Image by
    // blitting each sprite's decoded pixels at its packed position.
    std::vector<AtlasPage> BuildPages(const FpgDocument& doc, int32_t max_width, int32_t max_height, int32_t padding = 1);

    // Convenience: BuildPages + ExportImage each page as
    // "<base_name>_<page_index>.png" + a sidecar next to it under
    // `output_dir`. `sidecar_as_json` picks the format; the plain-text
    // form is one "code x y w h name" line per sprite, easy to parse
    // without a JSON dependency if the target engine doesn't have one.
    bool ExportToDirectory(const FpgDocument& doc, const std::string& output_dir, const std::string& base_name,
                            int32_t max_width, int32_t max_height, bool sidecar_as_json = true, int32_t padding = 1);
}
