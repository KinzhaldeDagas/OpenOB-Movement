#include "Trampoline.hpp"

#include <Windows.h>

#include <cstring>

namespace legstuff {

bool writeRelativeJump(PatchSite& site, std::uintptr_t address, const void* target, std::size_t length)
{
    if (length < 5 || length > sizeof(site.original) || !target) {
        return false;
    }

    DWORD oldProtect = 0;
    auto* patch = reinterpret_cast<std::uint8_t*>(address);
    if (!VirtualProtect(patch, length, PAGE_EXECUTE_READWRITE, &oldProtect)) {
        return false;
    }

    std::memcpy(site.original, patch, length);
    site.address = address;
    site.length = length;

    patch[0] = 0xE9;
    const auto rel = reinterpret_cast<std::intptr_t>(target) - static_cast<std::intptr_t>(address + 5);
    *reinterpret_cast<std::int32_t*>(patch + 1) = static_cast<std::int32_t>(rel);
    for (std::size_t i = 5; i < length; ++i) {
        patch[i] = 0x90;
    }

    FlushInstructionCache(GetCurrentProcess(), patch, length);

    DWORD ignored = 0;
    VirtualProtect(patch, length, oldProtect, &ignored);
    site.installed = true;
    return true;
}

bool restorePatch(PatchSite& site)
{
    if (!site.installed || !site.address || !site.length) {
        return true;
    }

    DWORD oldProtect = 0;
    auto* patch = reinterpret_cast<std::uint8_t*>(site.address);
    if (!VirtualProtect(patch, site.length, PAGE_EXECUTE_READWRITE, &oldProtect)) {
        return false;
    }

    std::memcpy(patch, site.original, site.length);
    FlushInstructionCache(GetCurrentProcess(), patch, site.length);

    DWORD ignored = 0;
    VirtualProtect(patch, site.length, oldProtect, &ignored);
    site.installed = false;
    return true;
}

} // namespace legstuff

