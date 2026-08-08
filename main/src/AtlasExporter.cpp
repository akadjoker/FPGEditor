#include "AtlasExporter.h"

#include <cstdio>
#include <unordered_map>

namespace AtlasExporter
{
    std::vector<AtlasPage> BuildPages(const FpgDocument& doc, int32_t max_width, int32_t max_height, int32_t padding)
    {
        std::vector<RectPacker::Input> inputs;
        inputs.reserve(doc.sprites.size());
        for (const FpgSprite& sprite : doc.sprites)
        {
            inputs.push_back({sprite.code, sprite.width, sprite.height});
        }

        std::vector<RectPacker::Page> packed = RectPacker::PackPages(inputs, max_width, max_height, padding);

        // code -> sprite index, so each placed rect can find its pixel data
        // without an O(n) scan per rect.
        std::unordered_map<int32_t, const FpgSprite*> by_code;
        by_code.reserve(doc.sprites.size());
        for (const FpgSprite& sprite : doc.sprites)
        {
            by_code[sprite.code] = &sprite;
        }

        std::vector<AtlasPage> pages;
        pages.reserve(packed.size());

        for (const RectPacker::Page& page : packed)
        {
            AtlasPage out;
            out.image = GenImageColor(page.atlas_width, page.atlas_height, BLANK);

            for (const RectPacker::PlacedRect& rect : page.placed)
            {
                auto it = by_code.find(rect.id);
                if (it == by_code.end())
                {
                    continue;
                }
                const FpgSprite& sprite = *it->second;

                Image sprite_image = FpgPreview::SpriteToImage(sprite, doc.palette);
                ImageDraw(&out.image, sprite_image,
                          Rectangle{0, 0, static_cast<float>(sprite.width), static_cast<float>(sprite.height)},
                          Rectangle{static_cast<float>(rect.x), static_cast<float>(rect.y),
                                    static_cast<float>(sprite.width), static_cast<float>(sprite.height)},
                          WHITE);
                UnloadImage(sprite_image);

                AtlasEntry entry;
                entry.code = sprite.code;
                entry.name = sprite.name;
                entry.x = rect.x;
                entry.y = rect.y;
                entry.width = sprite.width;
                entry.height = sprite.height;
                entry.points = sprite.points;
                out.entries.push_back(std::move(entry));
            }

            pages.push_back(std::move(out));
        }

        return pages;
    }

    namespace
    {
        bool WriteJsonSidecar(const AtlasPage& page, const std::string& path)
        {
            FILE* f = fopen(path.c_str(), "w");
            if (!f)
            {
                return false;
            }
            fprintf(f, "{\n  \"width\": %d,\n  \"height\": %d,\n  \"sprites\": [\n", page.image.width, page.image.height);
            for (size_t i = 0; i < page.entries.size(); ++i)
            {
                const AtlasEntry& e = page.entries[i];
                fprintf(f, "    { \"code\": %d, \"name\": \"%s\", \"x\": %d, \"y\": %d, \"w\": %d, \"h\": %d, \"points\": [",
                        e.code, e.name.c_str(), e.x, e.y, e.width, e.height);
                for (size_t p = 0; p < e.points.size(); ++p)
                {
                    fprintf(f, "%s[%d, %d]", p == 0 ? "" : ", ", e.points[p].x, e.points[p].y);
                }
                fprintf(f, "] }%s\n", i + 1 < page.entries.size() ? "," : "");
            }
            fprintf(f, "  ]\n}\n");
            fclose(f);
            return true;
        }

        bool WriteTextSidecar(const AtlasPage& page, const std::string& path)
        {
            FILE* f = fopen(path.c_str(), "w");
            if (!f)
            {
                return false;
            }
            // code x y w h name - one sprite per line, no dependency needed
            // to parse it on the game side.
            for (const AtlasEntry& e : page.entries)
            {
                fprintf(f, "%d %d %d %d %d %s\n", e.code, e.x, e.y, e.width, e.height, e.name.c_str());
            }
            fclose(f);
            return true;
        }
    }

    bool ExportToDirectory(const FpgDocument& doc, const std::string& output_dir, const std::string& base_name,
                            int32_t max_width, int32_t max_height, bool sidecar_as_json, int32_t padding)
    {
        std::vector<AtlasPage> pages = BuildPages(doc, max_width, max_height, padding);
        if (pages.empty())
        {
            return false;
        }

        bool ok = true;
        for (size_t i = 0; i < pages.size(); ++i)
        {
            const std::string png_path = output_dir + "/" + base_name + "_" + std::to_string(i) + ".png";
            const std::string sidecar_path = output_dir + "/" + base_name + "_" + std::to_string(i) + (sidecar_as_json ? ".json" : ".txt");

            ok = ExportImage(pages[i].image, png_path.c_str()) && ok;
            ok = (sidecar_as_json ? WriteJsonSidecar(pages[i], sidecar_path) : WriteTextSidecar(pages[i], sidecar_path)) && ok;

            UnloadImage(pages[i].image);
        }

        return ok;
    }
}
