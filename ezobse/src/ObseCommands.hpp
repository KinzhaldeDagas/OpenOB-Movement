#pragma once

#include "ObseLite.hpp"

namespace legstuff {

bool registerObseCommands(const obse::OBSEInterface* obse);

// Native entry points used by the future OBSE command shim.
bool commandSetSlowfall(void* actor, float magnitude, float terminalSpeed, unsigned flags, unsigned sourceId);
bool commandClearSlowfall(void* actor, unsigned sourceId);
bool commandSetClimbing(void* actor, float magnitude, float climbSpeed, unsigned flags, unsigned sourceId);
bool commandClearClimbing(void* actor, unsigned sourceId);
bool commandSetGroundedWalk(
    void* actor,
    float magnitude,
    float desiredSpeed,
    unsigned flags,
    unsigned sourceId);
bool commandSetGroundedSpeed(
    void* actor,
    float magnitude,
    float walkDesiredSpeed,
    float runDesiredSpeed,
    unsigned flags,
    unsigned sourceId);
bool commandSetGroundedSpeedScale(
    void* actor,
    float magnitude,
    float walkScale,
    float runScale,
    unsigned flags,
    unsigned sourceId);
bool commandClearGroundedWalk(void* actor, unsigned sourceId);
bool commandSetJump(
    void* actor,
    float magnitude,
    float jumpHeightScale,
    float jumpImpulseCap,
    unsigned flags,
    unsigned sourceId);
bool commandClearJump(void* actor, unsigned sourceId);

} // namespace legstuff
