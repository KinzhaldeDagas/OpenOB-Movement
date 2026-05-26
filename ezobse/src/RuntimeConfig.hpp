#pragma once

#include "ObseLite.hpp"

namespace legstuff {

struct RuntimeConfig {
    bool realLifeSpeed = false;
    bool playerAutoSpeed = true;
    bool playerUseOpenMWMovementSpeeds = true;
    float playerWalkScale = 1.0f;
    float playerRunScale = 1.0f;
    float playerWalkDesiredSpeed = 0.0f;
    float playerRunDesiredSpeed = 0.0f;
    bool playerPostSolveSpeedClamp = true;
    bool playerSyncAnimationSpeed = false;
    bool playerScaleAnimationRootMotion = true;
    bool playerAutoJump = true;
    float playerJumpHeightScale = 0.65f;
    float playerJumpImpulseCap = 0.0f;
    bool actorAutoSpeed = true;
    bool actorUseOpenMWMovementSpeeds = true;
    float actorWalkScale = 1.0f;
    float actorRunScale = 1.0f;
    float actorWalkDesiredSpeed = 0.0f;
    float actorRunDesiredSpeed = 0.0f;
    bool actorSyncAnimationSpeed = false;
    bool actorScaleAnimationRootMotion = true;
    bool actorAutoJump = true;
    float actorJumpHeightScale = 0.65f;
    float actorJumpImpulseCap = 0.0f;
    bool creatureSpeedEnabled = false;
    bool wolfSpeedAffectsMovement = true;
    bool deerSpeedAffectsMovement = true;
    bool horseSpeedAffectsMovement = true;
    bool debugLog = true;
    bool debugLogConfig = true;
    bool debugLogHooks = true;
    bool debugLogAutoSources = true;
    bool debugLogAdjustments = true;
    bool debugLogCommandRegistration = true;
    bool debugLogCommandCalls = false;
};

bool initializeRuntimeConfig(const obse::OBSEInterface* obse);
const RuntimeConfig& runtimeConfig();
const char* runtimeConfigPath();
const char* runtimeLogPath();
void runtimeLog(const char* message);

} // namespace legstuff
