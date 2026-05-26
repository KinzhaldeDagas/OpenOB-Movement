#include "RuntimeConfig.hpp"

#include <Windows.h>

#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>

namespace legstuff {
namespace {

RuntimeConfig g_config;
char g_iniPath[MAX_PATH * 2] = {};
char g_logPath[MAX_PATH * 2] = {};

constexpr const char* kIniRelativePath = "Data\\OBSE\\Plugins\\OpenOBMovement.ini";
constexpr const char* kLogRelativePath = "Data\\OBSE\\Plugins\\OpenOBMovement.log";

void joinPath(const char* root, const char* relative, char* out, std::size_t outSize)
{
    if (!out || outSize == 0) {
        return;
    }

    out[0] = '\0';
    if (root && root[0]) {
        strncpy_s(out, outSize, root, _TRUNCATE);
    } else {
        strncpy_s(out, outSize, ".", _TRUNCATE);
    }

    const std::size_t len = std::strlen(out);
    if (len > 0 && len + 1 < outSize && out[len - 1] != '\\' && out[len - 1] != '/') {
        out[len] = '\\';
        out[len + 1] = '\0';
    }
    strncat_s(out, outSize, relative, _TRUNCATE);
}

bool fileExists(const char* path)
{
    const DWORD attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

void ensureParentDirectories(const char* path)
{
    if (!path || !path[0]) {
        return;
    }

    char buffer[MAX_PATH * 2] = {};
    strncpy_s(buffer, sizeof(buffer), path, _TRUNCATE);

    for (char* cursor = buffer; *cursor; ++cursor) {
        if (*cursor != '\\' && *cursor != '/') {
            continue;
        }

        if (cursor == buffer || cursor[-1] == ':') {
            continue;
        }

        const char saved = *cursor;
        *cursor = '\0';
        CreateDirectoryA(buffer, nullptr);
        *cursor = saved;
    }
}

void writeDefaultIni(const char* path)
{
    ensureParentDirectories(path);
    std::ofstream out(path, std::ios::out | std::ios::trunc);
    if (!out) {
        return;
    }

    out
        << "; OpenOB Movement runtime config.\n"
        << "; OpenMW speed mapping is enabled by default for player, NPCs, and creatures.\n"
        << "; Scale values below 1.0 reduce the already selected movement speed as an extra cap.\n"
        << "; Set Real Life Speed=1 to use fixed real-life caps; [Creatures] still gates creature movement speed.\n"
        << "\n"
        << "[General]\n"
        << "Real Life Speed=0\n"
        << "\n"
        << "[Player]\n"
        << "bAutoGroundedSpeed=1\n"
        << "bUseOpenMWMovementSpeeds=1\n"
        << "fWalkScale=1.00\n"
        << "fRunScale=1.00\n"
        << "fWalkDesiredSpeed=0.0\n"
        << "fRunDesiredSpeed=0.0\n"
        << "bPostSolveSpeedClamp=1\n"
        << "bSyncAnimationSpeed=0\n"
        << "bScaleAnimationRootMotion=1\n"
        << "bAutoJump=1\n"
        << "fJumpHeightScale=0.65\n"
        << "fJumpImpulseCap=0.0\n"
        << "\n"
        << "[Actors]\n"
        << "bAutoGroundedSpeed=1\n"
        << "bUseOpenMWMovementSpeeds=1\n"
        << "fWalkScale=1.00\n"
        << "fRunScale=1.00\n"
        << "fWalkDesiredSpeed=0.0\n"
        << "fRunDesiredSpeed=0.0\n"
        << "bSyncAnimationSpeed=0\n"
        << "bScaleAnimationRootMotion=1\n"
        << "bAutoJump=1\n"
        << "fJumpHeightScale=0.65\n"
        << "fJumpImpulseCap=0.0\n"
        << "\n"
        << "[Creatures]\n"
        << "bEnableCreatureSpeed=0\n"
        << "bWolfSpeedAffectsMovement=1\n"
        << "bDeerSpeedAffectsMovement=1\n"
        << "bHorseSpeedAffectsMovement=1\n"
        << "\n"
        << "[Debug]\n"
        << "bLog=1\n"
        << "bLogConfig=1\n"
        << "bLogHooks=1\n"
        << "bLogAutoSources=1\n"
        << "bLogAdjustments=1\n"
        << "bLogCommandRegistration=1\n"
        << "bLogCommandCalls=0\n";
}

bool readBool(const char* section, const char* key, bool fallback)
{
    return GetPrivateProfileIntA(section, key, fallback ? 1 : 0, g_iniPath) != 0;
}

float readFloat(const char* section, const char* key, float fallback)
{
    char fallbackText[64] = {};
    std::snprintf(fallbackText, sizeof(fallbackText), "%.6g", fallback);

    char valueText[64] = {};
    GetPrivateProfileStringA(section, key, fallbackText, valueText, sizeof(valueText), g_iniPath);

    errno = 0;
    char* end = nullptr;
    const float value = std::strtof(valueText, &end);
    if (end == valueText || errno == ERANGE || !std::isfinite(value)) {
        return fallback;
    }

    return value;
}

void logConfig()
{
    char message[1400] = {};
    std::snprintf(
        message,
        sizeof(message),
        "config ini=%s realLifeSpeed=%u playerAutoSpeed=%u playerOpenMW=%u playerWalkScale=%.4f playerRunScale=%.4f playerWalkDesired=%.4f playerRunDesired=%.4f postSolveClamp=%u playerSyncAnim=%u playerRootMotionScale=%u playerAutoJump=%u playerJumpScale=%.4f playerJumpCap=%.4f actorAutoSpeed=%u actorOpenMW=%u actorWalkScale=%.4f actorRunScale=%.4f actorWalkDesired=%.4f actorRunDesired=%.4f actorSyncAnim=%u actorRootMotionScale=%u actorAutoJump=%u actorJumpScale=%.4f actorJumpCap=%.4f creatureSpeed=%u wolfSpeed=%u deerSpeed=%u horseSpeed=%u debugConfig=%u debugHooks=%u debugAuto=%u debugAdjust=%u debugCmdReg=%u debugCmdCalls=%u",
        g_iniPath,
        g_config.realLifeSpeed ? 1u : 0u,
        g_config.playerAutoSpeed ? 1u : 0u,
        g_config.playerUseOpenMWMovementSpeeds ? 1u : 0u,
        g_config.playerWalkScale,
        g_config.playerRunScale,
        g_config.playerWalkDesiredSpeed,
        g_config.playerRunDesiredSpeed,
        g_config.playerPostSolveSpeedClamp ? 1u : 0u,
        g_config.playerSyncAnimationSpeed ? 1u : 0u,
        g_config.playerScaleAnimationRootMotion ? 1u : 0u,
        g_config.playerAutoJump ? 1u : 0u,
        g_config.playerJumpHeightScale,
        g_config.playerJumpImpulseCap,
        g_config.actorAutoSpeed ? 1u : 0u,
        g_config.actorUseOpenMWMovementSpeeds ? 1u : 0u,
        g_config.actorWalkScale,
        g_config.actorRunScale,
        g_config.actorWalkDesiredSpeed,
        g_config.actorRunDesiredSpeed,
        g_config.actorSyncAnimationSpeed ? 1u : 0u,
        g_config.actorScaleAnimationRootMotion ? 1u : 0u,
        g_config.actorAutoJump ? 1u : 0u,
        g_config.actorJumpHeightScale,
        g_config.actorJumpImpulseCap,
        g_config.creatureSpeedEnabled ? 1u : 0u,
        g_config.wolfSpeedAffectsMovement ? 1u : 0u,
        g_config.deerSpeedAffectsMovement ? 1u : 0u,
        g_config.horseSpeedAffectsMovement ? 1u : 0u,
        g_config.debugLogConfig ? 1u : 0u,
        g_config.debugLogHooks ? 1u : 0u,
        g_config.debugLogAutoSources ? 1u : 0u,
        g_config.debugLogAdjustments ? 1u : 0u,
        g_config.debugLogCommandRegistration ? 1u : 0u,
        g_config.debugLogCommandCalls ? 1u : 0u);
    runtimeLog(message);
}

} // namespace

bool initializeRuntimeConfig(const obse::OBSEInterface* obse)
{
    const char* oblivionDir = nullptr;
    if (obse && obse->GetOblivionDirectory) {
        oblivionDir = obse->GetOblivionDirectory();
    }

    joinPath(oblivionDir, kIniRelativePath, g_iniPath, sizeof(g_iniPath));
    joinPath(oblivionDir, kLogRelativePath, g_logPath, sizeof(g_logPath));

    if (!fileExists(g_iniPath)) {
        writeDefaultIni(g_iniPath);
    }

    const bool realLifeAlias = readBool("General", "bRealLifeSpeed", g_config.realLifeSpeed);
    g_config.realLifeSpeed = readBool("General", "Real Life Speed", realLifeAlias);
    g_config.playerAutoSpeed = readBool("Player", "bAutoGroundedSpeed", g_config.playerAutoSpeed);
    g_config.playerUseOpenMWMovementSpeeds = readBool("Player", "bUseOpenMWMovementSpeeds", g_config.playerUseOpenMWMovementSpeeds);
    g_config.playerWalkScale = readFloat("Player", "fWalkScale", g_config.playerWalkScale);
    g_config.playerRunScale = readFloat("Player", "fRunScale", g_config.playerRunScale);
    g_config.playerWalkDesiredSpeed = readFloat("Player", "fWalkDesiredSpeed", g_config.playerWalkDesiredSpeed);
    g_config.playerRunDesiredSpeed = readFloat("Player", "fRunDesiredSpeed", g_config.playerRunDesiredSpeed);
    g_config.playerPostSolveSpeedClamp = readBool("Player", "bPostSolveSpeedClamp", g_config.playerPostSolveSpeedClamp);
    g_config.playerSyncAnimationSpeed = readBool("Player", "bSyncAnimationSpeed", g_config.playerSyncAnimationSpeed);
    g_config.playerScaleAnimationRootMotion = readBool("Player", "bScaleAnimationRootMotion", g_config.playerScaleAnimationRootMotion);
    g_config.playerAutoJump = readBool("Player", "bAutoJump", g_config.playerAutoJump);
    g_config.playerJumpHeightScale = readFloat("Player", "fJumpHeightScale", g_config.playerJumpHeightScale);
    g_config.playerJumpImpulseCap = readFloat("Player", "fJumpImpulseCap", g_config.playerJumpImpulseCap);
    g_config.actorAutoSpeed = readBool("Actors", "bAutoGroundedSpeed", g_config.actorAutoSpeed);
    g_config.actorUseOpenMWMovementSpeeds = readBool("Actors", "bUseOpenMWMovementSpeeds", g_config.actorUseOpenMWMovementSpeeds);
    g_config.actorWalkScale = readFloat("Actors", "fWalkScale", g_config.actorWalkScale);
    g_config.actorRunScale = readFloat("Actors", "fRunScale", g_config.actorRunScale);
    g_config.actorWalkDesiredSpeed = readFloat("Actors", "fWalkDesiredSpeed", g_config.actorWalkDesiredSpeed);
    g_config.actorRunDesiredSpeed = readFloat("Actors", "fRunDesiredSpeed", g_config.actorRunDesiredSpeed);
    g_config.actorSyncAnimationSpeed = readBool("Actors", "bSyncAnimationSpeed", g_config.actorSyncAnimationSpeed);
    g_config.actorScaleAnimationRootMotion = readBool("Actors", "bScaleAnimationRootMotion", g_config.actorScaleAnimationRootMotion);
    g_config.actorAutoJump = readBool("Actors", "bAutoJump", g_config.actorAutoJump);
    g_config.actorJumpHeightScale = readFloat("Actors", "fJumpHeightScale", g_config.actorJumpHeightScale);
    g_config.actorJumpImpulseCap = readFloat("Actors", "fJumpImpulseCap", g_config.actorJumpImpulseCap);
    g_config.creatureSpeedEnabled = readBool("Creatures", "bEnableCreatureSpeed", g_config.creatureSpeedEnabled);
    g_config.wolfSpeedAffectsMovement = readBool("Creatures", "bWolfSpeedAffectsMovement", g_config.wolfSpeedAffectsMovement);
    g_config.deerSpeedAffectsMovement = readBool("Creatures", "bDeerSpeedAffectsMovement", g_config.deerSpeedAffectsMovement);
    g_config.horseSpeedAffectsMovement = readBool("Creatures", "bHorseSpeedAffectsMovement", g_config.horseSpeedAffectsMovement);
    g_config.debugLog = readBool("Debug", "bLog", g_config.debugLog);
    g_config.debugLogConfig = readBool("Debug", "bLogConfig", g_config.debugLogConfig);
    g_config.debugLogHooks = readBool("Debug", "bLogHooks", g_config.debugLogHooks);
    g_config.debugLogAutoSources = readBool("Debug", "bLogAutoSources", g_config.debugLogAutoSources);
    g_config.debugLogAdjustments = readBool("Debug", "bLogAdjustments", g_config.debugLogAdjustments);
    g_config.debugLogCommandRegistration = readBool("Debug", "bLogCommandRegistration", g_config.debugLogCommandRegistration);
    g_config.debugLogCommandCalls = readBool("Debug", "bLogCommandCalls", g_config.debugLogCommandCalls);

    if (g_config.debugLogConfig) {
        logConfig();
    }
    return true;
}

const RuntimeConfig& runtimeConfig()
{
    return g_config;
}

const char* runtimeConfigPath()
{
    return g_iniPath;
}

const char* runtimeLogPath()
{
    return g_logPath;
}

void runtimeLog(const char* message)
{
    if (!g_config.debugLog || !message || !message[0] || !g_logPath[0]) {
        return;
    }

    ensureParentDirectories(g_logPath);

    SYSTEMTIME now{};
    GetLocalTime(&now);

    char timestamp[40] = {};
    std::snprintf(
        timestamp,
        sizeof(timestamp),
        "%04u-%02u-%02u %02u:%02u:%02u",
        static_cast<unsigned>(now.wYear),
        static_cast<unsigned>(now.wMonth),
        static_cast<unsigned>(now.wDay),
        static_cast<unsigned>(now.wHour),
        static_cast<unsigned>(now.wMinute),
        static_cast<unsigned>(now.wSecond));

    std::ofstream out(g_logPath, std::ios::out | std::ios::app);
    if (out) {
        out << timestamp << " " << message << "\n";
    }
}

} // namespace legstuff
