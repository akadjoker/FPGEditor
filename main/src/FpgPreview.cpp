#include "FpgPreview.h"

namespace FpgPreview
{
    Image SpriteToImage(const FpgSprite& sprite, const FpgPalette& palette)
    {
        Image image{};
        image.width = sprite.width;
        image.height = sprite.height;
        image.mipmaps = 1;
        image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

        auto* pixels = static_cast<uint8_t*>(RL_MALLOC(static_cast<size_t>(sprite.width) * sprite.height * 4));
        image.data = pixels;

        const size_t count = static_cast<size_t>(sprite.width) * sprite.height;
        for (size_t i = 0; i < count && i < sprite.pixels.size(); ++i)
        {
            const uint8_t index = sprite.pixels[i];
            uint8_t r = 0, g = 0, b = 0, a = 255;
            if (index == 0)
            {
                a = 0; // DIV's transparent-color convention
            }
            else if (index < palette.size())
            {
                r = palette[index].r;
                g = palette[index].g;
                b = palette[index].b;
            }
            pixels[i * 4 + 0] = r;
            pixels[i * 4 + 1] = g;
            pixels[i * 4 + 2] = b;
            pixels[i * 4 + 3] = a;
        }

        return image;
    }

    std::vector<SpritePreview> BuildPreviews(const FpgDocument& doc)
    {
        std::vector<SpritePreview> previews;
        previews.reserve(doc.sprites.size());

        for (const FpgSprite& sprite : doc.sprites)
        {
            Image image = SpriteToImage(sprite, doc.palette);
            SpritePreview preview;
            preview.code = sprite.code;
            preview.texture = LoadTextureFromImage(image);
            UnloadImage(image);
            previews.push_back(preview);
        }

        return previews;
    }

    void UnloadPreviews(std::vector<SpritePreview>& previews)
    {
        for (SpritePreview& preview : previews)
        {
            UnloadTexture(preview.texture);
        }
        previews.clear();
    }
}
