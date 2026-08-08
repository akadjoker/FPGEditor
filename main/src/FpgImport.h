#pragma once

// Imports an ordinary image file (PNG/BMP/...) as a new FpgSprite.
//
// Real FPG files are 8bpp palette-indexed with ONE 256-color palette
// shared by every sprite in the file (see FpgTypes.h) - so importing an
// RGBA image means quantizing it down to that shared palette, not just
// copying pixels across. If the document doesn't have a palette yet
// (brand new/empty file), one is built from the imported image itself;
// otherwise every pixel is mapped to its nearest existing palette entry
// so the new sprite stays consistent with whatever's already in the file.

#include "FpgTypes.h"

#include <string>

namespace FpgImport
{
    // Returns nullptr on failure (bad/unreadable file, or doc already at
    // 1000 sprites - see FpgDocument::NextFreeCode). On success, the new
    // sprite has already been added to `doc` and its pointer returned.
    FpgSprite* ImportImage(FpgDocument& doc, const std::string& path);
}
