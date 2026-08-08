#include "FpgLoader.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>

namespace FpgLoader
{
    namespace
    {
        std::string g_last_error;

        void SetError(const std::string& msg)
        {
            g_last_error = msg;
        }

        // Minimal little-endian cursor over an in-memory buffer, mirroring
        // divjs's vm/div_formats.js BinReader closely enough that this file
        // and that one should always agree on the format.
        struct Reader
        {
            const uint8_t* data = nullptr;
            size_t size = 0;
            size_t pos = 0;

            size_t Remaining() const { return pos <= size ? size - pos : 0; }

            bool ReadBytes(void* out, size_t n)
            {
                if (Remaining() < n) return false;
                std::memcpy(out, data + pos, n);
                pos += n;
                return true;
            }

            bool ReadU8(uint8_t& v) { return ReadBytes(&v, 1); }

            bool ReadI16(int16_t& v)
            {
                uint8_t b[2];
                if (!ReadBytes(b, 2)) return false;
                v = static_cast<int16_t>(b[0] | (b[1] << 8));
                return true;
            }

            bool ReadU16(uint16_t& v)
            {
                uint8_t b[2];
                if (!ReadBytes(b, 2)) return false;
                v = static_cast<uint16_t>(b[0] | (b[1] << 8));
                return true;
            }

            bool ReadI32(int32_t& v)
            {
                uint8_t b[4];
                if (!ReadBytes(b, 4)) return false;
                v = static_cast<int32_t>(b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24));
                return true;
            }

            void Skip(size_t n) { pos += n; }
        };

        std::string ReadCString(const uint8_t* bytes, size_t maxLen)
        {
            size_t end = 0;
            while (end < maxLen && bytes[end] != 0) ++end;
            return std::string(reinterpret_cast<const char*>(bytes), end);
        }

        constexpr int32_t kPaletteBytes = 768;
        // Trailing DAC gamma/reserved block present right after the palette
        // on both FPG and MAP files - see FpgTypes.h's header comment and
        // divjs's vm/div_formats.js (the exact bug this project fixed once
        // already, for the sibling MAP format).
        constexpr int32_t kPaletteGammaBytes = 576;
        constexpr int32_t kChunkHeaderBytes = 4 + 4 + 32 + 12 + 4 + 4 + 4; // code+regsize+name+fpname+w+h+ncpoints

        bool ReadPalette(Reader& r, FpgPalette& palette)
        {
            if (r.Remaining() < static_cast<size_t>(kPaletteBytes + kPaletteGammaBytes))
            {
                SetError("Truncated palette");
                return false;
            }
            palette.resize(256);
            for (int i = 0; i < 256; ++i)
            {
                uint8_t rgb[3];
                r.ReadBytes(rgb, 3);
                // 6-bit VGA DAC values (0-63) scaled to 0-255, same as
                // parsePalette768 in vm/div_formats.js.
                palette[i].r = static_cast<uint8_t>(std::min(255, rgb[0] * 4));
                palette[i].g = static_cast<uint8_t>(std::min(255, rgb[1] * 4));
                palette[i].b = static_cast<uint8_t>(std::min(255, rgb[2] * 4));
            }
            r.Skip(kPaletteGammaBytes);
            return true;
        }
    }

    std::optional<FpgDocument> Load(const std::string& path)
    {
        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file)
        {
            SetError("Could not open file: " + path);
            return std::nullopt;
        }

        const std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<uint8_t> buffer(static_cast<size_t>(size));
        if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
        {
            SetError("Could not read file: " + path);
            return std::nullopt;
        }

        Reader r{buffer.data(), buffer.size(), 0};

        uint8_t header[8];
        if (!r.ReadBytes(header, 8))
        {
            SetError("File too small to be an FPG");
            return std::nullopt;
        }
        const std::string magic = ReadCString(header, 7);
        uint8_t bpp = header[7];
        if (bpp == 0) bpp = 8;

        if (magic.rfind("fpg", 0) != 0 && magic.rfind("f16", 0) != 0 &&
            magic.rfind("f32", 0) != 0 && magic.rfind("f01", 0) != 0)
        {
            SetError("Not a DIV FPG file (magic='" + magic + "')");
            return std::nullopt;
        }
        if (bpp != 8)
        {
            SetError("Only 8bpp FPG files are supported right now");
            return std::nullopt;
        }

        FpgDocument doc;
        doc.path = path;
        doc.bpp = bpp;

        if (!ReadPalette(r, doc.palette))
        {
            return std::nullopt;
        }

        while (r.Remaining() >= static_cast<size_t>(kChunkHeaderBytes))
        {
            int32_t code = 0, regsize = 0, width = 0, height = 0, cpointCount = 0;
            uint8_t name[32];
            uint8_t fpname[12];

            r.ReadI32(code);
            r.ReadI32(regsize);
            r.ReadBytes(name, sizeof(name));
            r.ReadBytes(fpname, sizeof(fpname));
            r.ReadI32(width);
            r.ReadI32(height);
            r.ReadI32(cpointCount);

            if (code < 0 || code > 999 || width <= 0 || height <= 0 || cpointCount < 0 || cpointCount > 10000)
            {
                break; // matches parseDivFpgBuffer's end-of-sprites heuristic
            }

            FpgSprite sprite;
            sprite.code = code;
            sprite.name = ReadCString(name, sizeof(name));
            sprite.width = width;
            sprite.height = height;

            sprite.points.reserve(static_cast<size_t>(cpointCount));
            for (int32_t i = 0; i < cpointCount; ++i)
            {
                int16_t x = 0, y = 0;
                if (!r.ReadI16(x) || !r.ReadI16(y))
                {
                    SetError("Unexpected EOF in FPG control points");
                    return std::nullopt;
                }
                sprite.points.push_back(FpgPoint{x, y});
            }

            const size_t pixelBytes = static_cast<size_t>(width) * height;
            if (r.Remaining() < pixelBytes)
            {
                SetError("Unexpected EOF in FPG pixel data");
                return std::nullopt;
            }
            sprite.pixels.resize(pixelBytes);
            r.ReadBytes(sprite.pixels.data(), pixelBytes);

            doc.sprites.push_back(std::move(sprite));
        }

        return doc;
    }

    bool Save(const FpgDocument& doc, const std::string& path)
    {
        if (doc.bpp != 8)
        {
            SetError("Only 8bpp FPG files are supported right now");
            return false;
        }

        std::ofstream file(path, std::ios::binary | std::ios::trunc);
        if (!file)
        {
            SetError("Could not open file for writing: " + path);
            return false;
        }

        // "fpg" + 0x1a 0x0d 0x0a + one pad byte to fill the 7-byte magic
        // field, then the bpp byte (0 means 8bpp, matching real files).
        const uint8_t header[8] = {'f', 'p', 'g', 0x1a, 0x0d, 0x0a, 0x00, 0x00};
        file.write(reinterpret_cast<const char*>(header), sizeof(header));

        FpgPalette palette = doc.palette;
        palette.resize(256);
        for (const FpgColor& c : palette)
        {
            // Reverse of the *4 scale-up on load: back to 6-bit DAC values.
            const uint8_t rgb[3] = {static_cast<uint8_t>(c.r / 4), static_cast<uint8_t>(c.g / 4), static_cast<uint8_t>(c.b / 4)};
            file.write(reinterpret_cast<const char*>(rgb), 3);
        }
        std::vector<uint8_t> gammaPad(kPaletteGammaBytes, 0);
        file.write(reinterpret_cast<const char*>(gammaPad.data()), gammaPad.size());

        for (const FpgSprite& sprite : doc.sprites)
        {
            int32_t code = sprite.code;
            int32_t regsize = 0;
            file.write(reinterpret_cast<const char*>(&code), 4);
            file.write(reinterpret_cast<const char*>(&regsize), 4);

            char name[32] = {};
            std::strncpy(name, sprite.name.c_str(), sizeof(name) - 1);
            file.write(name, sizeof(name));

            char fpname[12] = {};
            file.write(fpname, sizeof(fpname));

            int32_t width = sprite.width;
            int32_t height = sprite.height;
            int32_t cpointCount = static_cast<int32_t>(sprite.points.size());
            file.write(reinterpret_cast<const char*>(&width), 4);
            file.write(reinterpret_cast<const char*>(&height), 4);
            file.write(reinterpret_cast<const char*>(&cpointCount), 4);

            for (const FpgPoint& p : sprite.points)
            {
                int16_t x = static_cast<int16_t>(p.x);
                int16_t y = static_cast<int16_t>(p.y);
                file.write(reinterpret_cast<const char*>(&x), 2);
                file.write(reinterpret_cast<const char*>(&y), 2);
            }

            file.write(reinterpret_cast<const char*>(sprite.pixels.data()), sprite.pixels.size());
        }

        if (!file)
        {
            SetError("Write failed: " + path);
            return false;
        }
        return true;
    }

    const std::string& GetLastError()
    {
        return g_last_error;
    }
}
