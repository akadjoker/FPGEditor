#include "FpgTypes.h"

#include <algorithm>

FpgSprite* FpgDocument::FindByCode(int32_t code)
{
    auto it = std::find_if(sprites.begin(), sprites.end(), [code](const FpgSprite& s) { return s.code == code; });
    return it == sprites.end() ? nullptr : &(*it);
}

const FpgSprite* FpgDocument::FindByCode(int32_t code) const
{
    auto it = std::find_if(sprites.begin(), sprites.end(), [code](const FpgSprite& s) { return s.code == code; });
    return it == sprites.end() ? nullptr : &(*it);
}

int32_t FpgDocument::NextFreeCode() const
{
    for (int32_t code = 0; code <= 999; ++code)
    {
        if (!FindByCode(code))
        {
            return code;
        }
    }
    return -1;
}

FpgSprite& FpgDocument::AddSprite(FpgSprite sprite)
{
    IsDirty = true;
    sprites.push_back(std::move(sprite));
    return sprites.back();
}

bool FpgDocument::RemoveByCode(int32_t code)
{
    auto it = std::find_if(sprites.begin(), sprites.end(), [code](const FpgSprite& s) { return s.code == code; });
    if (it == sprites.end())
    {
        return false;
    }
    sprites.erase(it);
    IsDirty = true;
    return true;
}
