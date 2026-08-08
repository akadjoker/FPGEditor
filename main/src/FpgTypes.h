#pragma once

// In-memory representation of a DIV Games Studio .fpg file.
//
// Real FPG binary layout (confirmed against DIV Games Studio's own
// src/runtime/f.c and cross-checked this session porting real .fpg/.map
// assets through divjs):
//
//   header:  magic[7] + bpp(1)                                  (8 bytes)
//   if bpp==8: palette  768 bytes (256 * RGB, 6-bit DAC values)
//              + 576-byte reserved/gamma block right after it
//              (present on both FPG and MAP - a MAP-format decoder
//              that skips the palette but not this block ends up
//              reading every subsequent field 576 bytes early, which
//              is exactly the "background looks torn/mirrored" bug
//              this project fixed once already; don't repeat it here)
//   per sprite, repeated until EOF:
//     code(4) + regsize(4, unused) + name[32] + fpname[12, unused]
//     + width(4) + height(4) + ncpoints(4)
//     + ncpoints * (x:int16, y:int16)   -- (-1,-1) marks an undefined point
//     + width*height bytes of palette-index (bpp8) pixel data
//
// Control point 0 is DIV's convention for a sprite's pivot/hotspot;
// editors traditionally show it distinctly from the rest.

#include <cstdint>
#include <string>
#include <vector>

struct FpgPoint
{
    int32_t x = -1;
    int32_t y = -1;

    bool IsDefined() const
    {
        return !(x == -1 && y == -1);
    }
};

struct FpgColor
{
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
};

// 256-entry RGB palette shared by every 8bpp sprite in the file.
using FpgPalette = std::vector<FpgColor>;

struct FpgSprite
{
    int32_t code = 0;                    // 0-999, the id scripts reference (GRAPH/FILE)
    std::string name;
    int32_t width = 0;
    int32_t height = 0;
    std::vector<FpgPoint> points;        // points[0] is the pivot by convention
    std::vector<uint8_t> pixels;         // width*height palette indices (bpp8)

    FpgPoint GetPivot() const
    {
        return points.empty() ? FpgPoint{} : points[0];
    }
};

struct FpgDocument
{
    std::string path;                    // empty until first Load/SaveAs
    uint8_t bpp = 8;
    FpgPalette palette;
    std::vector<FpgSprite> sprites;

    bool IsDirty = false;

    FpgSprite* FindByCode(int32_t code);
    const FpgSprite* FindByCode(int32_t code) const;

    // Smallest unused code in [0,999], DIV's own valid range. Returns
    // -1 if the file is full (extremely unlikely - that's 1000 sprites).
    int32_t NextFreeCode() const;

    FpgSprite& AddSprite(FpgSprite sprite);
    bool RemoveByCode(int32_t code);
};
