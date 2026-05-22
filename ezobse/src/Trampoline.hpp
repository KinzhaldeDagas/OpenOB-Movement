#pragma once

#include <cstddef>
#include <cstdint>

namespace legstuff {

struct PatchSite {
    std::uintptr_t address = 0;
    std::size_t length = 0;
    std::uint8_t original[16] = {};
    bool installed = false;
};

bool writeRelativeJump(PatchSite& site, std::uintptr_t address, const void* target, std::size_t length);
bool restorePatch(PatchSite& site);

} // namespace legstuff

