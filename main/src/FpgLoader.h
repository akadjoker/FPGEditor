#pragma once

// Binary read/write for real DIV .fpg files. See FpgTypes.h for the
// exact layout this round-trips.

#include "FpgTypes.h"

#include <optional>
#include <string>

namespace FpgLoader
{
    // Returns std::nullopt on failure; check GetLastError() for why
    // (bad magic, truncated file, unsupported bpp, ...).
    std::optional<FpgDocument> Load(const std::string& path);

    // Overwrites `path` with `doc` in the real FPG binary format so it
    // stays loadable by DIV/divjs. Returns false on failure.
    bool Save(const FpgDocument& doc, const std::string& path);

    const std::string& GetLastError();
}
