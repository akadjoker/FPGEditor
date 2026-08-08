#include "FpgImport.h"

#include "raylib.h"

#include <filesystem>
#include <unordered_map>
#include <vector>

namespace FpgImport
{
    namespace
    {
        struct ColorKey
        {
            uint8_t r, g, b;
            bool operator==(const ColorKey& o) const { return r == o.r && g == o.g && b == o.b; }
        };

        struct ColorKeyHash
        {
            size_t operator()(const ColorKey& c) const
            {
                return (static_cast<size_t>(c.r) << 16) | (static_cast<size_t>(c.g) << 8) | c.b;
            }
        };

        // Builds a fresh 256-entry palette from this image's own colors:
        // index 0 stays reserved for DIV's transparent-color convention,
        // the rest are the image's most-frequent colors. Simple frequency
        // cutoff, not a real quantizer (median-cut/octree) - fine for
        // pixel-art-sized sprites, will lose fidelity on photographic
        // source images with thousands of distinct colors.
        FpgPalette BuildPaletteFromImage(const Color* pixels, int count)
        {
            std::unordered_map<ColorKey, int, ColorKeyHash> histogram;
            for (int i = 0; i < count; ++i)
            {
                const Color& c = pixels[i];
                if (c.a < 128)
                {
                    continue; // transparent pixels don't contribute a color
                }
                histogram[ColorKey{c.r, c.g, c.b}]++;
            }

            std::vector<std::pair<ColorKey, int>> sorted(histogram.begin(), histogram.end());
            std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { return a.second > b.second; });

            FpgPalette palette(256, FpgColor{0, 0, 0});
            const size_t usable = std::min<size_t>(sorted.size(), 255);
            for (size_t i = 0; i < usable; ++i)
            {
                palette[i + 1] = FpgColor{sorted[i].first.r, sorted[i].first.g, sorted[i].first.b};
            }
            return palette;
        }

        int NearestPaletteIndex(const FpgPalette& palette, uint8_t r, uint8_t g, uint8_t b)
        {
            // Linear scan over <=255 entries - fine per-pixel cost for
            // sprite-sized images; would want a kd-tree for anything larger.
            int best_index = 1;
            int best_dist = INT32_MAX;
            for (int i = 1; i < static_cast<int>(palette.size()); ++i)
            {
                const FpgColor& c = palette[i];
                const int dr = static_cast<int>(c.r) - r;
                const int dg = static_cast<int>(c.g) - g;
                const int db = static_cast<int>(c.b) - b;
                const int dist = dr * dr + dg * dg + db * db;
                if (dist < best_dist)
                {
                    best_dist = dist;
                    best_index = i;
                    if (dist == 0)
                    {
                        break;
                    }
                }
            }
            return best_index;
        }
    }

    FpgSprite* ImportImage(FpgDocument& doc, const std::string& path)
    {
        if (!FileExists(path.c_str()))
        {
            return nullptr;
        }

        Image image = LoadImage(path.c_str());
        if (image.data == nullptr)
        {
            return nullptr;
        }
        ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

        const int32_t code = doc.NextFreeCode();
        if (code < 0)
        {
            UnloadImage(image);
            return nullptr;
        }

        Color* pixels = LoadImageColors(image);
        const int pixel_count = image.width * image.height;

        const bool building_new_palette = doc.palette.empty() || doc.sprites.empty();
        if (building_new_palette)
        {
            doc.palette = BuildPaletteFromImage(pixels, pixel_count);
        }

        FpgSprite sprite;
        sprite.code = code;
        sprite.name = std::filesystem::path(path).stem().string();
        sprite.width = image.width;
        sprite.height = image.height;
        sprite.pixels.resize(static_cast<size_t>(pixel_count));

        for (int i = 0; i < pixel_count; ++i)
        {
            const Color& c = pixels[i];
            sprite.pixels[i] = (c.a < 128) ? 0 : static_cast<uint8_t>(NearestPaletteIndex(doc.palette, c.r, c.g, c.b));
        }
        sprite.points.push_back(FpgPoint{image.width / 2, image.height / 2}); // pivot

        UnloadImageColors(pixels);
        UnloadImage(image);

        return &doc.AddSprite(std::move(sprite));
    }
}
