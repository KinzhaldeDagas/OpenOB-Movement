#include "Hooks.hpp"
#include "ObseCommands.hpp"
#include "ObseLite.hpp"
#include "RuntimeConfig.hpp"

#include <Windows.h>

namespace {

constexpr std::uint32_t kPluginVersion = 1;

} // namespace

extern "C" __declspec(dllexport) bool OBSEPlugin_Query(const legstuff::obse::OBSEInterface* obse, legstuff::obse::PluginInfo* info)
{
    if (!info) {
        return false;
    }

    info->infoVersion = legstuff::obse::PluginInfo::kInfoVersion;
    info->name = "OpenOB Movement";
    info->version = kPluginVersion;

    if (!obse || obse->isEditor) {
        return false;
    }

    return true;
}

extern "C" __declspec(dllexport) bool OBSEPlugin_Load(const legstuff::obse::OBSEInterface* obse)
{
    legstuff::initializeRuntimeConfig(obse);

    if (!legstuff::registerObseCommands(obse)) {
        legstuff::runtimeLog("registerObseCommands failed");
        return false;
    }

    const bool hooksInstalled = legstuff::installHooks();
    if (legstuff::runtimeConfig().debugLogHooks) {
        legstuff::runtimeLog(hooksInstalled ? "hooks installed" : "installHooks failed");
    }
    return hooksInstalled;
}

BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_DETACH) {
        legstuff::removeHooks();
    }
    return TRUE;
}
