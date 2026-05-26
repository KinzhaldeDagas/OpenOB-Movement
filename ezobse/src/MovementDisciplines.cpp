#include "MovementDisciplines.hpp"

#include "Raycast.hpp"
#include "RuntimeConfig.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <unordered_map>

namespace legstuff {

namespace {

constexpr float kMinPositiveSpeed = 1.0f;
constexpr float kMinHorizontalIntentSpeed = 1.0f;
constexpr float kTes4WorldToHavokScale = 0.142876729f;
constexpr float kRealLifeWalkDesiredSpeed = 14.0f;     // 1.40 m/s, with 10 Havok units ~= 1 meter.
constexpr float kRealLifeRunDesiredSpeed = 37.0f;      // 3.70 m/s.
constexpr float kRealLifeSwimWalkDesiredSpeed = 8.0f;  // 0.80 m/s.
constexpr float kRealLifeSwimRunDesiredSpeed = 14.0f;  // 1.40 m/s.
constexpr float kRealLifeJumpImpulseCap = 4.5f;        // 0.45 m jump height, stored at proxy+0x31C.
constexpr std::uint32_t kAutoPlayerSourceId = 0x4D4D0001;
constexpr std::uint32_t kAutoActorSourceId = 0x4D4D0002;
constexpr std::uint32_t kRealLifeSourceId = 0x4F4F0001;
bool g_loggedAutoPlayerSpeed = false;
bool g_loggedAutoPlayerJump = false;
bool g_loggedAutoActorSpeed = false;
bool g_loggedAutoActorJump = false;
bool g_loggedRealLifeSpeed = false;
bool g_loggedRealLifeCreatureSpeedSkip = false;
bool g_loggedGroundedAdjust = false;
bool g_loggedGroundedVelocityAdjust = false;
bool g_loggedGroundSupportSnapshot = false;
bool g_loggedJumpAdjust = false;
bool g_loggedRelaxedGroundMode = false;
bool g_loggedGroundModeReject = false;
bool g_loggedGroundCandidateReject = false;
bool g_loggedGroundTargetReject = false;
bool g_loggedAnimationSpeedAdjust = false;
bool g_loggedAnimationSpeedRestore = false;
bool g_loggedAnimationRootMotionScale = false;

struct GroundedTargetSpeed {
    bool valid = false;
    float speed = 0.0f;
    bool allowIncrease = false;
    bool fromOpenMW = false;
    bool fromRealLife = false;
    float openMWSpeed = 0.0f;
    float openMWScale = 1.0f;
    float vanillaSpeed = 0.0f;
};

struct ManagedAnimScaleSlot {
    void* sequence = nullptr;
    float base = 1.0f;
    float lastWritten = 1.0f;
    bool active = false;
};

struct ManagedAnimScale {
    ManagedAnimScaleSlot primary;
    ManagedAnimScaleSlot secondary;
};

std::unordered_map<std::uintptr_t, ManagedAnimScale> g_managedAnimScales;

struct TransientRootMotionScale {
    tes::ActorAnimData* animData = nullptr;
    float primary = 1.0f;
    float secondary = 1.0f;
    bool restorePrimary = false;
    bool restoreSecondary = false;
    bool active = false;
};

std::array<TransientRootMotionScale, 8> g_transientRootMotionScales;

void logOnce(bool& gate, const char* message)
{
    if (!gate) {
        runtimeLog(message);
        gate = true;
    }
}

void logGroundSupportSnapshot(tes::ProxyView proxy, const char* reason, tes::GroundMovementMode mode, std::uint32_t movementFlags)
{
    if (g_loggedGroundSupportSnapshot || !runtimeConfig().debugLogAdjustments) {
        return;
    }

    const tes::SInt32 support = proxy.supportStatus();
    const bool supportStatusValid = support >= tes::kSupport_None && support <= tes::kSupport_AcceptedGround;
    const bool supportVectorsValid = support == tes::kSupport_AcceptedGround;
    const tes::NiPoint3 normal = supportVectorsValid ? proxy.supportNormal() : tes::NiPoint3{};
    const tes::NiPoint3 supportVector = supportVectorsValid ? proxy.supportVector() : tes::NiPoint3{};
    const bool swimming = tes::movementModeIsSwimming(mode);
    float desiredSq = proxy.desiredX() * proxy.desiredX() + proxy.desiredY() * proxy.desiredY();
    float velocitySq = proxy.velocityX() * proxy.velocityX() + proxy.velocityY() * proxy.velocityY();
    if (swimming) {
        desiredSq += proxy.desiredZ() * proxy.desiredZ();
        velocitySq += proxy.velocityZ() * proxy.velocityZ();
    }
    const float desiredSpeed = std::sqrt(std::max(desiredSq, 0.0f));
    const float velocitySpeed = std::sqrt(std::max(velocitySq, 0.0f));
    char message[768] = {};
    std::snprintf(
        message,
        sizeof(message),
        "movement support snapshot reason=%s mode=%u moveFlags=0x%04X ctrlFlags=0x%X active=%u pending=%u effective=%u support=%d supportGate=%u desired=%.4f desiredZ=%.4f velocity=%.4f velocityZ=%.4f normal=(%.4f,%.4f,%.4f) supportVector=(%.4f,%.4f,%.4f) slope=%.4f endpoints=(%.4f,%.4f) probe=%.4f capsule=%.4f",
        reason ? reason : "unknown",
        static_cast<unsigned>(mode),
        static_cast<unsigned>(movementFlags),
        static_cast<unsigned>(proxy.flags()),
        static_cast<unsigned>(proxy.activeStateId()),
        static_cast<unsigned>(proxy.pendingStateId()),
        static_cast<unsigned>(proxy.effectiveStateId()),
        static_cast<int>(supportStatusValid ? support : -1),
        static_cast<unsigned>(proxy.supportGate()),
        desiredSpeed,
        proxy.desiredZ(),
        velocitySpeed,
        proxy.velocityZ(),
        normal.x,
        normal.y,
        normal.z,
        supportVector.x,
        supportVector.y,
        supportVector.z,
        proxy.supportSlopeAngle(),
        proxy.supportEndpointHeight0(),
        proxy.supportEndpointHeight1(),
        proxy.supportProbeDistance(),
        proxy.capsuleHeight());
    logOnce(g_loggedGroundSupportSnapshot, message);
}

bool nearlyEqual(float lhs, float rhs)
{
    const float scale = std::max({1.0f, std::fabs(lhs), std::fabs(rhs)});
    return std::fabs(lhs - rhs) <= scale * 0.001f;
}

bool animationSyncEnabled(tes::Actor* actor)
{
    const RuntimeConfig& config = runtimeConfig();
    return tes::isPlayerActor(actor) ? config.playerSyncAnimationSpeed : config.actorSyncAnimationSpeed;
}

bool animationRootMotionScaleEnabled(tes::Actor* actor)
{
    const RuntimeConfig& config = runtimeConfig();
    return tes::isPlayerActor(actor) ? config.playerScaleAnimationRootMotion : config.actorScaleAnimationRootMotion;
}

template <class Fn>
void visitActorAnimData(tes::Actor* actor, Fn fn)
{
    if (!actor) {
        return;
    }

    auto* firstPersonOrActor = tes::getActorAnimData(actor, false);
    if (firstPersonOrActor) {
        fn(firstPersonOrActor);
    }

    if (!tes::isPlayerActor(actor)) {
        return;
    }

    auto* thirdPerson = tes::getActorAnimData(actor, true);
    if (thirdPerson && thirdPerson != firstPersonOrActor) {
        fn(thirdPerson);
    }
}

bool applyAnimationScaleSlot(float& field, void* sequence, float scale, ManagedAnimScaleSlot& state)
{
    const float current = field;
    if (!std::isfinite(current) || current <= 0.0f) {
        return false;
    }

    if (!state.active || !nearlyEqual(current, state.lastWritten)) {
        state.base = current;
    }
    if (!std::isfinite(state.base) || state.base <= 0.0f) {
        state.base = current;
    }

    const float target = state.base * scale;
    if (!std::isfinite(target) || target <= 0.0f) {
        return false;
    }

    state.sequence = sequence;
    state.lastWritten = target;
    state.active = true;

    if (!nearlyEqual(current, target)) {
        field = target;
        return true;
    }

    return false;
}

bool restoreAnimationScaleSlot(float& field, ManagedAnimScaleSlot& state)
{
    if (!state.active) {
        return false;
    }

    bool changed = false;
    const float current = field;
    if (std::isfinite(state.base) && state.base > 0.0f && std::isfinite(current) && nearlyEqual(current, state.lastWritten)) {
        if (!nearlyEqual(current, state.base)) {
            field = state.base;
            changed = true;
        }
    }

    state = {};
    return changed;
}

bool applyActorAnimationSpeedScale(tes::Actor* actor, float scale, tes::GroundMovementMode mode)
{
    if (!actor || !std::isfinite(scale) || scale <= 0.0f) {
        return false;
    }

    if (runtimeConfig().realLifeSpeed || !animationSyncEnabled(actor)) {
        return false;
    }

    bool changed = false;
    visitActorAnimData(actor, [&](tes::ActorAnimData* animData) {
        tes::ActorAnimDataView view(animData);
        if (!view.valid()) {
            return;
        }

        auto& managed = g_managedAnimScales[reinterpret_cast<std::uintptr_t>(animData)];
        changed = applyAnimationScaleSlot(view.primaryPlaybackScale(), view.primarySequence(), scale, managed.primary) || changed;
        changed = applyAnimationScaleSlot(view.secondaryPlaybackScale(), view.secondarySequence(), scale, managed.secondary) || changed;
    });

    if (changed && !g_loggedAnimationSpeedAdjust && runtimeConfig().debugLogAdjustments) {
        char message[192] = {};
        std::snprintf(
            message,
            sizeof(message),
            "grounded animation speed adjusted mode=%u scale=%.4f actor=%p",
            static_cast<unsigned>(mode),
            scale,
            static_cast<void*>(actor));
        logOnce(g_loggedAnimationSpeedAdjust, message);
    }

    return changed;
}

bool restoreActorAnimationSpeed(tes::Actor* actor)
{
    if (!actor) {
        return false;
    }

    bool changed = false;
    visitActorAnimData(actor, [&](tes::ActorAnimData* animData) {
        auto it = g_managedAnimScales.find(reinterpret_cast<std::uintptr_t>(animData));
        if (it == g_managedAnimScales.end()) {
            return;
        }

        tes::ActorAnimDataView view(animData);
        if (view.valid()) {
            changed = restoreAnimationScaleSlot(view.primaryPlaybackScale(), it->second.primary) || changed;
            changed = restoreAnimationScaleSlot(view.secondaryPlaybackScale(), it->second.secondary) || changed;
        }
        if (!it->second.primary.active && !it->second.secondary.active) {
            g_managedAnimScales.erase(it);
        }
    });

    if (changed && !g_loggedAnimationSpeedRestore && runtimeConfig().debugLogAdjustments) {
        char message[160] = {};
        std::snprintf(message, sizeof(message), "grounded animation speed restored actor=%p", static_cast<void*>(actor));
        logOnce(g_loggedAnimationSpeedRestore, message);
    }

    return changed;
}

float groundedWalkScaleForMode(tes::GroundMovementMode mode, const EffectiveGroundedWalk& groundedWalk)
{
    switch (mode) {
    case tes::GroundMovementMode::Walk:
        return groundedWalk.walkScale;
    case tes::GroundMovementMode::Run:
        return groundedWalk.runScale;
    default:
        return 1.0f;
    }
}

float realLifeDesiredSpeedForMode(tes::GroundMovementMode mode)
{
    switch (mode) {
    case tes::GroundMovementMode::Walk:
        return kRealLifeWalkDesiredSpeed;
    case tes::GroundMovementMode::Run:
        return kRealLifeRunDesiredSpeed;
    case tes::GroundMovementMode::SwimWalk:
        return kRealLifeSwimWalkDesiredSpeed;
    case tes::GroundMovementMode::SwimRun:
        return kRealLifeSwimRunDesiredSpeed;
    default:
        return 0.0f;
    }
}

float realLifeRootMotionScale(tes::Actor* actor, tes::GroundMovementMode mode)
{
    const float targetSpeed = realLifeDesiredSpeedForMode(mode);
    const float vanillaSpeed = tes::actorVanillaMovementSpeed(actor);
    const float vanillaHavokSpeed = vanillaSpeed * kTes4WorldToHavokScale;
    if (!std::isfinite(targetSpeed) || targetSpeed <= 0.0f || !std::isfinite(vanillaHavokSpeed) || vanillaHavokSpeed <= 0.0f) {
        return 1.0f;
    }
    return targetSpeed / vanillaHavokSpeed;
}

float groundedWalkRootMotionScale(tes::Actor* actor, tes::GroundMovementMode mode, const EffectiveGroundedWalk& groundedWalk)
{
    if (groundedWalk.realLifeSpeed) {
        return realLifeRootMotionScale(actor, mode);
    }

    float scale = groundedWalkScaleForMode(mode, groundedWalk);
    if (!std::isfinite(scale) || scale <= 0.0f) {
        scale = 1.0f;
    }

    if (groundedWalk.useOpenMWMovementSpeeds) {
        const float openMWScale = tes::actorOpenMWGroundMovementScale(actor, mode);
        if (std::isfinite(openMWScale) && openMWScale >= 0.0f) {
            scale = scale < 1.0f ? std::min(scale, openMWScale) : openMWScale;
        }
    }

    return scale;
}

TransientRootMotionScale* findTransientRootMotionSlot(tes::ActorAnimData* animData)
{
    for (auto& slot : g_transientRootMotionScales) {
        if (slot.active && slot.animData == animData) {
            return &slot;
        }
    }

    return nullptr;
}

TransientRootMotionScale* allocateTransientRootMotionSlot()
{
    for (auto& slot : g_transientRootMotionScales) {
        if (!slot.active) {
            return &slot;
        }
    }

    return nullptr;
}

template <class T>
void upsertBySource(std::vector<T>& values, const T& source)
{
    auto it = std::find_if(values.begin(), values.end(), [&](const T& existing) {
        return existing.sourceId == source.sourceId;
    });

    if (it == values.end()) {
        values.push_back(source);
    } else {
        *it = source;
    }
}

template <class T>
void eraseBySource(std::vector<T>& values, std::uint32_t sourceId)
{
    values.erase(std::remove_if(values.begin(), values.end(), [&](const T& existing) {
        return existing.sourceId == sourceId;
    }), values.end());
}

EffectiveSlowfall combineSlowfall(const std::vector<SlowfallSource>& sources)
{
    EffectiveSlowfall result;
    for (const auto& source : sources) {
        if (source.magnitude <= 0.0f) {
            continue;
        }
        const float speed = std::max(source.terminalSpeed, kMinPositiveSpeed);
        if (!result.active || speed < result.terminalSpeed) {
            result.terminalSpeed = speed;
        }
        result.magnitude = std::max(result.magnitude, source.magnitude);
        result.flags |= source.flags;
        result.active = true;
    }
    return result;
}

EffectiveClimbing combineClimbing(const std::vector<ClimbingSource>& sources)
{
    EffectiveClimbing result;
    for (const auto& source : sources) {
        if (source.magnitude <= 0.0f) {
            continue;
        }
        result.climbSpeed = std::max(result.climbSpeed, source.climbSpeed);
        result.magnitude = std::max(result.magnitude, source.magnitude);
        result.flags |= source.flags;
        result.active = true;
    }
    return result;
}

void mergeGroundedWalkSource(EffectiveGroundedWalk& result, const GroundedWalkSource& source)
{
    if (source.magnitude <= 0.0f) {
        return;
    }

    bool sourceActive = false;
    if (std::isfinite(source.walkDesiredSpeed) && source.walkDesiredSpeed > 0.0f) {
        const float desiredSpeed = std::max(source.walkDesiredSpeed, kMinPositiveSpeed);
        if (result.walkDesiredSpeed <= 0.0f || desiredSpeed < result.walkDesiredSpeed) {
            result.walkDesiredSpeed = desiredSpeed;
        }
        sourceActive = true;
    }
    if (std::isfinite(source.runDesiredSpeed) && source.runDesiredSpeed > 0.0f) {
        const float desiredSpeed = std::max(source.runDesiredSpeed, kMinPositiveSpeed);
        if (result.runDesiredSpeed <= 0.0f || desiredSpeed < result.runDesiredSpeed) {
            result.runDesiredSpeed = desiredSpeed;
        }
        sourceActive = true;
    }
    if (std::isfinite(source.walkScale) && source.walkScale > 0.0f && source.walkScale < result.walkScale) {
        result.walkScale = source.walkScale;
        sourceActive = true;
    }
    if (std::isfinite(source.runScale) && source.runScale > 0.0f && source.runScale < result.runScale) {
        result.runScale = source.runScale;
        sourceActive = true;
    }
    if (source.useOpenMWMovementSpeeds) {
        result.useOpenMWMovementSpeeds = true;
        sourceActive = true;
    }
    if (source.realLifeSpeed) {
        result.walkDesiredSpeed = kRealLifeWalkDesiredSpeed;
        result.runDesiredSpeed = kRealLifeRunDesiredSpeed;
        result.walkScale = 1.0f;
        result.runScale = 1.0f;
        result.useOpenMWMovementSpeeds = false;
        result.realLifeSpeed = true;
        sourceActive = true;
    }

    if (!sourceActive) {
        return;
    }

    result.magnitude = std::max(result.magnitude, source.magnitude);
    result.flags |= source.flags;
    result.active = true;
}

EffectiveGroundedWalk combineGroundedWalk(const std::vector<GroundedWalkSource>& sources)
{
    EffectiveGroundedWalk result;
    for (const auto& source : sources) {
        mergeGroundedWalkSource(result, source);
    }
    return result;
}

void mergeJumpSource(EffectiveJump& result, const JumpSource& source)
{
    if (source.magnitude <= 0.0f) {
        return;
    }

    bool sourceActive = false;
    if (std::isfinite(source.jumpHeightScale) && source.jumpHeightScale > 0.0f && source.jumpHeightScale < result.jumpHeightScale) {
        result.jumpHeightScale = source.jumpHeightScale;
        sourceActive = true;
    }
    if (std::isfinite(source.jumpImpulseCap) && source.jumpImpulseCap > 0.0f) {
        const float cap = std::max(source.jumpImpulseCap, kMinPositiveSpeed);
        if (result.jumpImpulseCap <= 0.0f || cap < result.jumpImpulseCap) {
            result.jumpImpulseCap = cap;
        }
        sourceActive = true;
    }

    if (!sourceActive) {
        return;
    }

    result.magnitude = std::max(result.magnitude, source.magnitude);
    result.flags |= source.flags;
    result.active = true;
}

EffectiveJump combineJump(const std::vector<JumpSource>& sources)
{
    EffectiveJump result;
    for (const auto& source : sources) {
        mergeJumpSource(result, source);
    }
    return result;
}

void mergeAutoConfig(tes::Actor* actor, EffectiveDisciplines& effective)
{
    if (!actor) {
        return;
    }

    const bool isPlayer = tes::isPlayerActor(actor);
    const RuntimeConfig& config = runtimeConfig();
    const bool actorSpeedEnabled = tes::actorCreatureSpeedAffectsMovement(actor);
    if (config.realLifeSpeed) {
        effective = EffectiveDisciplines{};

        if (actorSpeedEnabled) {
            GroundedWalkSource movement;
            movement.sourceId = kRealLifeSourceId;
            movement.magnitude = 1.0f;
            movement.walkDesiredSpeed = kRealLifeWalkDesiredSpeed;
            movement.runDesiredSpeed = kRealLifeRunDesiredSpeed;
            movement.walkScale = 1.0f;
            movement.runScale = 1.0f;
            movement.realLifeSpeed = true;
            mergeGroundedWalkSource(effective.groundedWalk, movement);
        }

        JumpSource jump;
        jump.sourceId = kRealLifeSourceId;
        jump.magnitude = 1.0f;
        jump.jumpHeightScale = 1.0f;
        jump.jumpImpulseCap = kRealLifeJumpImpulseCap;
        mergeJumpSource(effective.jump, jump);

        if (config.debugLogAutoSources) {
            if (actorSpeedEnabled) {
                logOnce(g_loggedRealLifeSpeed, "real life movement override active");
            } else {
                logOnce(g_loggedRealLifeCreatureSpeedSkip, "real life movement override skipped by creature speed config");
            }
        }
        return;
    }

    if (isPlayer && config.playerAutoSpeed) {
        GroundedWalkSource source;
        source.sourceId = kAutoPlayerSourceId;
        source.magnitude = 1.0f;
        source.walkDesiredSpeed = config.playerWalkDesiredSpeed;
        source.runDesiredSpeed = config.playerRunDesiredSpeed;
        source.walkScale = config.playerWalkScale;
        source.runScale = config.playerRunScale;
        source.useOpenMWMovementSpeeds = config.playerUseOpenMWMovementSpeeds;
        mergeGroundedWalkSource(effective.groundedWalk, source);
        if (config.debugLogAutoSources) {
            logOnce(g_loggedAutoPlayerSpeed, "auto player movement speed source active");
        }
    }

    if (isPlayer && config.playerAutoJump) {
        JumpSource source;
        source.sourceId = kAutoPlayerSourceId;
        source.magnitude = 1.0f;
        source.jumpHeightScale = config.playerJumpHeightScale;
        source.jumpImpulseCap = config.playerJumpImpulseCap;
        mergeJumpSource(effective.jump, source);
        if (config.debugLogAutoSources) {
            logOnce(g_loggedAutoPlayerJump, "auto player jump source active");
        }
    }

    if (!isPlayer && config.actorAutoSpeed && actorSpeedEnabled) {
        GroundedWalkSource source;
        source.sourceId = kAutoActorSourceId;
        source.magnitude = 1.0f;
        source.walkDesiredSpeed = config.actorWalkDesiredSpeed;
        source.runDesiredSpeed = config.actorRunDesiredSpeed;
        source.walkScale = config.actorWalkScale;
        source.runScale = config.actorRunScale;
        source.useOpenMWMovementSpeeds = config.actorUseOpenMWMovementSpeeds;
        mergeGroundedWalkSource(effective.groundedWalk, source);
        if (config.debugLogAutoSources) {
            logOnce(g_loggedAutoActorSpeed, "auto non-player movement speed source active");
        }
    }

    if (!isPlayer && config.actorAutoJump) {
        JumpSource source;
        source.sourceId = kAutoActorSourceId;
        source.magnitude = 1.0f;
        source.jumpHeightScale = config.actorJumpHeightScale;
        source.jumpImpulseCap = config.actorJumpImpulseCap;
        mergeJumpSource(effective.jump, source);
        if (config.debugLogAutoSources) {
            logOnce(g_loggedAutoActorJump, "auto non-player jump source active");
        }
    }
}

void applySlowfall(tes::ProxyView proxy, const EffectiveSlowfall& slowfall)
{
    const auto state = proxy.effectiveStateId();
    if (state != tes::kState_InAir && state != tes::kState_Jumping) {
        return;
    }

    // Oblivion fall timer accumulation at 0x890740 checks -velocityZ.
    const float terminal = std::max(slowfall.terminalSpeed, kMinPositiveSpeed);
    if (proxy.velocityZ() < -terminal) {
        proxy.velocityZ() = -terminal;
    }

    proxy.fallTimer() = 0.0f;
    proxy.flags() &= ~tes::kFlag_FallImpactPending;
}

bool applyJumpImpulse(tes::ProxyView proxy, const EffectiveJump& jump)
{
    if (proxy.pendingStateId() != tes::kState_Jumping) {
        return false;
    }

    const float original = proxy.jumpImpulse();
    if (!std::isfinite(original) || original == 0.0f) {
        return false;
    }

    float target = original;
    if (std::isfinite(jump.jumpHeightScale) && jump.jumpHeightScale > 0.0f && jump.jumpHeightScale < 1.0f) {
        target *= jump.jumpHeightScale;
    }
    if (std::isfinite(jump.jumpImpulseCap) && jump.jumpImpulseCap > 0.0f) {
        const float cap = std::max(jump.jumpImpulseCap, kMinPositiveSpeed);
        if (std::fabs(target) > cap) {
            target = std::copysign(cap, target);
        }
    }

    if (!std::isfinite(target) || std::fabs(target) >= std::fabs(original)) {
        return false;
    }

    proxy.jumpImpulse() = target;
    if (!g_loggedJumpAdjust && runtimeConfig().debugLogAdjustments) {
        char message[160] = {};
        std::snprintf(message, sizeof(message), "jump impulse adjusted original=%.4f target=%.4f", original, target);
        logOnce(g_loggedJumpAdjust, message);
    }
    return true;
}

bool hasGroundedWalkIntent(tes::ProxyView proxy)
{
    const float x = proxy.desiredX();
    const float y = proxy.desiredY();
    return x * x + y * y >= kMinHorizontalIntentSpeed * kMinHorizontalIntentSpeed;
}

bool hasAnyMovementIntent(tes::ProxyView proxy)
{
    const float x = proxy.desiredX();
    const float y = proxy.desiredY();
    const float z = proxy.desiredZ();
    return x * x + y * y + z * z >= kMinHorizontalIntentSpeed * kMinHorizontalIntentSpeed;
}

float desiredSpeedForMode(tes::ProxyView proxy, tes::GroundMovementMode mode)
{
    const float x = proxy.desiredX();
    const float y = proxy.desiredY();
    float speedSq = x * x + y * y;
    if (tes::movementModeIsSwimming(mode)) {
        const float z = proxy.desiredZ();
        speedSq += z * z;
    }

    if (!std::isfinite(speedSq) || speedSq <= 0.0f) {
        return 0.0f;
    }
    return std::sqrt(speedSq);
}

void scaleDesiredVectorForMode(tes::ProxyView proxy, tes::GroundMovementMode mode, float scale)
{
    proxy.desiredX() *= scale;
    proxy.desiredY() *= scale;
    if (tes::movementModeIsSwimming(mode)) {
        proxy.desiredZ() *= scale;
    }
}

float solvedVelocitySpeedForMode(tes::ProxyView proxy, tes::GroundMovementMode mode)
{
    const float x = proxy.velocityX();
    const float y = proxy.velocityY();
    float speedSq = x * x + y * y;
    if (tes::movementModeIsSwimming(mode)) {
        const float z = proxy.velocityZ();
        speedSq += z * z;
    }

    if (!std::isfinite(speedSq) || speedSq <= 0.0f) {
        return 0.0f;
    }
    return std::sqrt(speedSq);
}

void scaleSolvedVelocityForMode(tes::ProxyView proxy, tes::GroundMovementMode mode, float scale)
{
    proxy.velocityX() *= scale;
    proxy.velocityY() *= scale;
    if (tes::movementModeIsSwimming(mode)) {
        proxy.velocityZ() *= scale;
    }
}

bool isMovementDesiredVectorCandidate(tes::ProxyView proxy, tes::GroundMovementMode mode)
{
    const auto state = proxy.effectiveStateId();
    if ((proxy.flags() & tes::kFlag_SitSleepSpecial) != 0) {
        return false;
    }
    if (tes::movementModeIsSwimming(mode)) {
        return state == tes::kState_Swimming && hasAnyMovementIntent(proxy);
    }

    return state == tes::kState_OnGround && hasGroundedWalkIntent(proxy);
}

tes::GroundMovementMode groundedModeForDesiredVector(tes::ProxyView proxy, tes::Actor* actor, std::uint32_t& flagsOut)
{
    flagsOut = tes::actorMovementFlags(actor);
    tes::GroundMovementMode mode = tes::actorMovementModeFromFlags(flagsOut, true, true);
    if (mode != tes::GroundMovementMode::None) {
        return mode;
    }

    if ((flagsOut & tes::kMoveFlag_Swimming) != 0) {
        if (!hasAnyMovementIntent(proxy)) {
            return tes::GroundMovementMode::None;
        }
    } else if (!hasGroundedWalkIntent(proxy)) {
        return tes::GroundMovementMode::None;
    }

    mode = tes::actorMovementModeFromFlags(flagsOut, false, true);
    if (mode != tes::GroundMovementMode::None && runtimeConfig().debugLogAdjustments) {
        char message[192] = {};
        std::snprintf(
            message,
            sizeof(message),
            "movement mode accepted from desired vector flags=0x%04X mode=%u",
            static_cast<unsigned>(flagsOut),
            static_cast<unsigned>(mode));
        logOnce(g_loggedRelaxedGroundMode, message);
    }
    return mode;
}

GroundedTargetSpeed groundedTargetSpeed(
    tes::GroundMovementMode mode,
    float currentSpeed,
    const EffectiveGroundedWalk& groundedWalk,
    tes::Actor* actor)
{
    GroundedTargetSpeed result;
    float targetSpeed = 0.0f;
    float scale = 1.0f;
    switch (mode) {
    case tes::GroundMovementMode::Walk:
    case tes::GroundMovementMode::SwimWalk:
        targetSpeed = groundedWalk.walkDesiredSpeed;
        scale = groundedWalk.walkScale;
        break;
    case tes::GroundMovementMode::Run:
    case tes::GroundMovementMode::SwimRun:
        targetSpeed = groundedWalk.runDesiredSpeed;
        scale = groundedWalk.runScale;
        break;
    default:
        return result;
    }

    if (groundedWalk.realLifeSpeed) {
        const float realLifeSpeed = realLifeDesiredSpeedForMode(mode);
        if (std::isfinite(realLifeSpeed) && realLifeSpeed > 0.0f) {
            result.speed = std::max(realLifeSpeed, kMinPositiveSpeed);
            result.allowIncrease = true;
            result.fromRealLife = true;
            result.valid = true;
        }
        return result;
    }

    if (groundedWalk.useOpenMWMovementSpeeds) {
        result.vanillaSpeed = tes::actorVanillaMovementSpeed(actor);
        result.openMWSpeed = tes::actorOpenMWGroundMovementSpeed(actor, mode);
        if (std::isfinite(result.openMWSpeed) && result.openMWSpeed == 0.0f) {
            targetSpeed = 0.0f;
            result.openMWScale = 0.0f;
            result.fromOpenMW = true;
            result.allowIncrease = true;
            result.valid = true;
        } else if (std::isfinite(result.vanillaSpeed) && result.vanillaSpeed > 0.0f &&
            std::isfinite(result.openMWSpeed) && result.openMWSpeed > 0.0f) {
            result.openMWScale = result.openMWSpeed / result.vanillaSpeed;
            const float openMWTarget = currentSpeed * result.openMWScale;
            targetSpeed = targetSpeed > 0.0f ? std::min(targetSpeed, openMWTarget) : openMWTarget;
            result.fromOpenMW = true;
            result.allowIncrease = true;
            result.valid = true;
        }
    }

    if (result.fromOpenMW && result.openMWSpeed == 0.0f) {
        result.speed = 0.0f;
        return result;
    }

    if (std::isfinite(scale) && scale > 0.0f && scale < 1.0f) {
        const float scaledTarget = currentSpeed * scale;
        targetSpeed = targetSpeed > 0.0f ? std::min(targetSpeed, scaledTarget) : scaledTarget;
        result.valid = true;
    }

    if (!std::isfinite(targetSpeed) || targetSpeed < 0.0f || (!result.valid && targetSpeed <= 0.0f)) {
        return result;
    }

    result.speed = targetSpeed == 0.0f ? 0.0f : std::max(targetSpeed, kMinPositiveSpeed);
    return result;
}

bool applyGroundedWalkDesiredVector(tes::ProxyView proxy, tes::Actor* actor, const EffectiveGroundedWalk& groundedWalk)
{
    std::uint32_t movementFlags = 0;
    const tes::GroundMovementMode mode = groundedModeForDesiredVector(proxy, actor, movementFlags);
    if (mode == tes::GroundMovementMode::None) {
        if (runtimeConfig().debugLogAdjustments) {
            char message[192] = {};
            std::snprintf(
                message,
                sizeof(message),
                "movement speed rejected mode flags=0x%04X activeState=%u pendingState=%u desiredX=%.4f desiredY=%.4f desiredZ=%.4f",
                static_cast<unsigned>(movementFlags),
                static_cast<unsigned>(proxy.activeStateId()),
                static_cast<unsigned>(proxy.pendingStateId()),
                proxy.desiredX(),
                proxy.desiredY(),
                proxy.desiredZ());
            logOnce(g_loggedGroundModeReject, message);
        }
        return false;
    }

    if (!isMovementDesiredVectorCandidate(proxy, mode)) {
        if (runtimeConfig().debugLogAdjustments) {
            char message[192] = {};
            std::snprintf(
                message,
                sizeof(message),
                "movement speed rejected candidate flags=0x%04X activeState=%u pendingState=%u effectiveState=%u controllerFlags=0x%X support=%d desiredX=%.4f desiredY=%.4f desiredZ=%.4f",
                static_cast<unsigned>(movementFlags),
                static_cast<unsigned>(proxy.activeStateId()),
                static_cast<unsigned>(proxy.pendingStateId()),
                static_cast<unsigned>(proxy.effectiveStateId()),
                static_cast<unsigned>(proxy.flags()),
                static_cast<int>(proxy.supportStatus()),
                proxy.desiredX(),
                proxy.desiredY(),
                proxy.desiredZ());
            logOnce(g_loggedGroundCandidateReject, message);
        }
        return false;
    }

    const float currentSpeed = desiredSpeedForMode(proxy, mode);
    if (currentSpeed <= 0.0f) {
        return false;
    }

    const GroundedTargetSpeed target = groundedTargetSpeed(mode, currentSpeed, groundedWalk, actor);
    if (!target.valid) {
        if (runtimeConfig().debugLogAdjustments) {
            char message[256] = {};
            std::snprintf(
                message,
                sizeof(message),
                "movement speed rejected target mode=%u current=%.4f walkScale=%.4f runScale=%.4f openMW=%u realLife=%u",
                static_cast<unsigned>(mode),
                currentSpeed,
                groundedWalk.walkScale,
                groundedWalk.runScale,
                groundedWalk.useOpenMWMovementSpeeds ? 1u : 0u,
                groundedWalk.realLifeSpeed ? 1u : 0u);
            logOnce(g_loggedGroundTargetReject, message);
        }
        return false;
    }

    if (target.speed == 0.0f) {
        proxy.desiredX() = 0.0f;
        proxy.desiredY() = 0.0f;
        if (tes::movementModeIsSwimming(mode)) {
            proxy.desiredZ() = 0.0f;
        }
        restoreActorAnimationSpeed(actor);
        if (!g_loggedGroundedAdjust && runtimeConfig().debugLogAdjustments) {
            char message[288] = {};
            std::snprintf(
                message,
                sizeof(message),
                "movement desired speed adjusted mode=%u original=%.4f target=0.0000 vanillaSpeed=%.4f openMWSpeed=%.4f openMWScale=%.4f openMW=%u realLife=%u",
                static_cast<unsigned>(mode),
                currentSpeed,
                target.fromOpenMW ? target.vanillaSpeed : tes::actorVanillaMovementSpeed(actor),
                target.openMWSpeed,
                target.openMWScale,
                target.fromOpenMW ? 1u : 0u,
                target.fromRealLife ? 1u : 0u);
            logOnce(g_loggedGroundedAdjust, message);
        }
        logGroundSupportSnapshot(proxy, "desired-adjust", mode, movementFlags);
        return true;
    }

    const float targetSq = target.speed * target.speed;
    const float currentSq = currentSpeed * currentSpeed;
    if (!std::isfinite(currentSq) || (!target.allowIncrease && currentSq <= targetSq) ||
        (target.allowIncrease && nearlyEqual(currentSpeed, target.speed))) {
        return false;
    }

    const float scale = target.speed / currentSpeed;
    scaleDesiredVectorForMode(proxy, mode, scale);
    applyActorAnimationSpeedScale(actor, scale, mode);
    if (!g_loggedGroundedAdjust && runtimeConfig().debugLogAdjustments) {
        char message[288] = {};
        std::snprintf(
            message,
            sizeof(message),
            "movement desired speed adjusted mode=%u original=%.4f target=%.4f vanillaSpeed=%.4f openMWSpeed=%.4f openMWScale=%.4f openMW=%u realLife=%u",
            static_cast<unsigned>(mode),
            currentSpeed,
            target.speed,
            target.fromOpenMW ? target.vanillaSpeed : tes::actorVanillaMovementSpeed(actor),
            target.openMWSpeed,
            target.openMWScale,
            target.fromOpenMW ? 1u : 0u,
            target.fromRealLife ? 1u : 0u);
        logOnce(g_loggedGroundedAdjust, message);
    }
    logGroundSupportSnapshot(proxy, "desired-adjust", mode, movementFlags);
    return true;
}

bool applyGroundedWalkSolvedVelocity(tes::ProxyView proxy, tes::Actor* actor, const EffectiveGroundedWalk& groundedWalk)
{
    if (!runtimeConfig().realLifeSpeed && !runtimeConfig().playerPostSolveSpeedClamp) {
        return false;
    }

    std::uint32_t movementFlags = 0;
    const tes::GroundMovementMode mode = groundedModeForDesiredVector(proxy, actor, movementFlags);
    if (mode == tes::GroundMovementMode::None || !isMovementDesiredVectorCandidate(proxy, mode)) {
        return false;
    }

    const float desiredSpeed = desiredSpeedForMode(proxy, mode);
    if (desiredSpeed <= 0.0f) {
        return false;
    }

    if (desiredSpeed < kMinPositiveSpeed) {
        return false;
    }

    const float velocitySpeed = solvedVelocitySpeedForMode(proxy, mode);
    if (velocitySpeed <= desiredSpeed) {
        return false;
    }

    const float scale = desiredSpeed / velocitySpeed;
    scaleSolvedVelocityForMode(proxy, mode, scale);

    if (!g_loggedGroundedVelocityAdjust && runtimeConfig().debugLogAdjustments) {
        char message[224] = {};
        std::snprintf(
            message,
            sizeof(message),
            "movement solved velocity adjusted mode=%u original=%.4f target=%.4f flags=0x%04X support=%d",
            static_cast<unsigned>(mode),
            velocitySpeed,
            desiredSpeed,
            static_cast<unsigned>(movementFlags),
            static_cast<int>(proxy.supportStatus()));
        logOnce(g_loggedGroundedVelocityAdjust, message);
    }

    logGroundSupportSnapshot(proxy, "velocity-adjust", mode, movementFlags);

    (void)groundedWalk;
    return true;
}

bool cachedContactHasClimbableTarget(std::uint8_t* entry, tes::Actor* actor)
{
    auto* rootCollidable = tes::field<void*>(entry, 0x28);
    if (!rootCollidable) {
        return true;
    }

    auto* object = tes::resolveHitObject(rootCollidable);
    auto* owner = tes::refFromNiObject(object);
    if (!owner) {
        return true;
    }

    if (owner == reinterpret_cast<tes::Ref*>(actor)) {
        return false;
    }

    return !tes::isActor(owner);
}

bool hasHorizontalClimbIntent(tes::ProxyView proxy)
{
    const float x = proxy.desiredX();
    const float y = proxy.desiredY();
    return x * x + y * y >= kMinHorizontalIntentSpeed * kMinHorizontalIntentSpeed;
}

bool hasWallLikeCachedContact(tes::ProxyView proxy, tes::Actor* actor)
{
    auto* contacts = reinterpret_cast<std::uint8_t*>(proxy.contactArray());
    auto count = proxy.contactCount();
    if (!contacts || count <= 0) {
        return false;
    }
    if (count > 5) {
        count = 5;
    }

    auto* rawProxy = reinterpret_cast<tes::BhkCharacterController*>(proxy.raw);
    const tes::NiPoint3 up = tes::controllerUpVector(rawProxy);

    for (tes::SInt32 i = 0; i < count; ++i) {
        auto* entry = contacts + i * 0x30;
        const float nx = tes::field<float>(entry, 0x10);
        const float ny = tes::field<float>(entry, 0x14);
        const float nz = tes::field<float>(entry, 0x18);
        const float lenSq = nx * nx + ny * ny + nz * nz;
        if (lenSq < 0.25f || lenSq > 4.0f) {
            continue;
        }
        if (!cachedContactHasClimbableTarget(entry, actor)) {
            continue;
        }

        const float verticalDot = nx * up.x + ny * up.y + nz * up.z;
        if (std::fabs(verticalDot) < 0.35f) {
            return true;
        }
    }

    return false;
}

bool hasForwardWallProbe(tes::BhkCharacterController* rawProxy, tes::Actor* actor)
{
    tes::RaycastHit hit;
    return tes::castForwardMovementRay(actor, rawProxy, hit) && tes::isClimbableWorldHit(actor, rawProxy, hit);
}

void applyClimbing(tes::ProxyView proxy, tes::Actor* actor, const EffectiveClimbing& climbing)
{
    if (proxy.effectiveStateId() == tes::kState_Swimming || (proxy.flags() & tes::kFlag_SitSleepSpecial) != 0) {
        return;
    }

    if (!hasHorizontalClimbIntent(proxy)) {
        return;
    }

    auto* rawProxy = reinterpret_cast<tes::BhkCharacterController*>(proxy.raw);
    if (!hasForwardWallProbe(rawProxy, actor) && !hasWallLikeCachedContact(proxy, actor)) {
        return;
    }

    const float climbSpeed = std::max(climbing.climbSpeed, kMinPositiveSpeed);

    // First-pass wall attachment after forward ray/cache validation.
    // Ledge assist stays as direct velocity editing; TES4's transient push
    // channel at +0x2F0/+0x300 is knockback/collision-response machinery.
    const tes::NiPoint3 up = tes::controllerUpVector(rawProxy);
    float verticalVelocity = proxy.velocityX() * up.x + proxy.velocityY() * up.y + proxy.velocityZ() * up.z;
    if (verticalVelocity < 0.0f) {
        proxy.velocityX() -= verticalVelocity * up.x;
        proxy.velocityY() -= verticalVelocity * up.y;
        proxy.velocityZ() -= verticalVelocity * up.z;
        verticalVelocity = 0.0f;
    }
    const float verticalDelta = std::max(climbSpeed - verticalVelocity, 0.0f);
    proxy.velocityX() += verticalDelta * up.x;
    proxy.velocityY() += verticalDelta * up.y;
    proxy.velocityZ() += verticalDelta * up.z;

    proxy.fallTimer() = 0.0f;
    proxy.flags() &= ~tes::kFlag_FallImpactPending;
}

} // namespace

void DisciplineRegistry::setSlowfall(std::uintptr_t actor, const SlowfallSource& source)
{
    if (!actor || !source.sourceId) {
        return;
    }
    upsertBySource(actors_[actor].slowfall, source);
}

void DisciplineRegistry::clearSlowfall(std::uintptr_t actor, std::uint32_t sourceId)
{
    auto it = actors_.find(actor);
    if (it == actors_.end()) {
        return;
    }
    eraseBySource(it->second.slowfall, sourceId);
    if (it->second.slowfall.empty() && it->second.climbing.empty() && it->second.groundedWalk.empty() && it->second.jump.empty()) {
        actors_.erase(it);
    }
}

void DisciplineRegistry::setClimbing(std::uintptr_t actor, const ClimbingSource& source)
{
    if (!actor || !source.sourceId) {
        return;
    }
    upsertBySource(actors_[actor].climbing, source);
}

void DisciplineRegistry::clearClimbing(std::uintptr_t actor, std::uint32_t sourceId)
{
    auto it = actors_.find(actor);
    if (it == actors_.end()) {
        return;
    }
    eraseBySource(it->second.climbing, sourceId);
    if (it->second.slowfall.empty() && it->second.climbing.empty() && it->second.groundedWalk.empty() && it->second.jump.empty()) {
        actors_.erase(it);
    }
}

void DisciplineRegistry::setGroundedWalk(std::uintptr_t actor, const GroundedWalkSource& source)
{
    if (!actor || !source.sourceId) {
        return;
    }
    upsertBySource(actors_[actor].groundedWalk, source);
}

void DisciplineRegistry::clearGroundedWalk(std::uintptr_t actor, std::uint32_t sourceId)
{
    auto it = actors_.find(actor);
    if (it == actors_.end()) {
        return;
    }
    eraseBySource(it->second.groundedWalk, sourceId);
    if (it->second.slowfall.empty() && it->second.climbing.empty() && it->second.groundedWalk.empty() && it->second.jump.empty()) {
        actors_.erase(it);
    }
}

void DisciplineRegistry::setJump(std::uintptr_t actor, const JumpSource& source)
{
    if (!actor || !source.sourceId) {
        return;
    }
    upsertBySource(actors_[actor].jump, source);
}

void DisciplineRegistry::clearJump(std::uintptr_t actor, std::uint32_t sourceId)
{
    auto it = actors_.find(actor);
    if (it == actors_.end()) {
        return;
    }
    eraseBySource(it->second.jump, sourceId);
    if (it->second.slowfall.empty() && it->second.climbing.empty() && it->second.groundedWalk.empty() && it->second.jump.empty()) {
        actors_.erase(it);
    }
}

void DisciplineRegistry::clearActor(std::uintptr_t actor)
{
    restoreActorAnimationSpeed(reinterpret_cast<tes::Actor*>(actor));
    actors_.erase(actor);
}

EffectiveDisciplines DisciplineRegistry::effectiveFor(std::uintptr_t actor) const
{
    EffectiveDisciplines result;
    auto it = actors_.find(actor);
    if (it == actors_.end()) {
        return result;
    }

    result.slowfall = combineSlowfall(it->second.slowfall);
    result.climbing = combineClimbing(it->second.climbing);
    result.groundedWalk = combineGroundedWalk(it->second.groundedWalk);
    result.jump = combineJump(it->second.jump);
    return result;
}

DisciplineRegistry& registry()
{
    static DisciplineRegistry instance;
    return instance;
}

void beginAnimationMovementExtraction(tes::Actor* actor, tes::ActorAnimData* animData)
{
    const bool realLifeSpeed = runtimeConfig().realLifeSpeed;
    if (!actor || !animData || (!realLifeSpeed && (!animationRootMotionScaleEnabled(actor) || animationSyncEnabled(actor)))) {
        return;
    }

    if (findTransientRootMotionSlot(animData) || !tes::actorPassesAvailabilityGate(actor)) {
        return;
    }

    const std::uint32_t movementFlags = tes::actorMovementFlags(actor);
    const tes::GroundMovementMode mode = tes::actorGroundMovementModeFromFlags(movementFlags, true);
    if (mode == tes::GroundMovementMode::None) {
        return;
    }

    auto effective = registry().effectiveFor(reinterpret_cast<std::uintptr_t>(actor));
    mergeAutoConfig(actor, effective);
    if (!effective.groundedWalk.active) {
        return;
    }

    const float scale = groundedWalkRootMotionScale(actor, mode, effective.groundedWalk);
    if (!std::isfinite(scale) || scale < 0.0f || nearlyEqual(scale, 1.0f)) {
        return;
    }

    auto* slot = allocateTransientRootMotionSlot();
    if (!slot) {
        return;
    }

    tes::ActorAnimDataView view(animData);
    if (!view.valid()) {
        return;
    }

    const float primary = view.primaryPlaybackScale();
    const float secondary = view.secondaryPlaybackScale();

    slot->animData = animData;
    slot->primary = primary;
    slot->secondary = secondary;
    slot->restorePrimary = std::isfinite(primary) && primary > 0.0f;
    slot->restoreSecondary = std::isfinite(secondary) && secondary > 0.0f;
    slot->active = slot->restorePrimary || slot->restoreSecondary;
    if (!slot->active) {
        *slot = {};
        return;
    }

    if (slot->restorePrimary) {
        view.primaryPlaybackScale() = primary * scale;
    }
    if (slot->restoreSecondary) {
        view.secondaryPlaybackScale() = secondary * scale;
    }

    if (!g_loggedAnimationRootMotionScale && runtimeConfig().debugLogAdjustments) {
        char message[224] = {};
        std::snprintf(
            message,
            sizeof(message),
            "grounded animation root motion scaled mode=%u scale=%.4f flags=0x%04X actor=%p animData=%p",
            static_cast<unsigned>(mode),
            scale,
            static_cast<unsigned>(movementFlags),
            static_cast<void*>(actor),
            static_cast<void*>(animData));
        logOnce(g_loggedAnimationRootMotionScale, message);
    }
}

void endAnimationMovementExtraction(tes::ActorAnimData* animData)
{
    if (!animData) {
        return;
    }

    auto* slot = findTransientRootMotionSlot(animData);
    if (!slot) {
        return;
    }

    tes::ActorAnimDataView view(animData);
    if (view.valid()) {
        if (slot->restorePrimary) {
            view.primaryPlaybackScale() = slot->primary;
        }
        if (slot->restoreSecondary) {
            view.secondaryPlaybackScale() = slot->secondary;
        }
    }

    *slot = {};
}

bool applyPostStateUpdate(tes::BhkCharacterController* rawProxy)
{
    tes::ProxyView proxy(rawProxy);
    if (!proxy.valid()) {
        return false;
    }

    tes::RecoveredActor recovered;
    if (!tes::recoverActorFromProxy(rawProxy, recovered)) {
        return false;
    }

    const auto actorId = reinterpret_cast<std::uintptr_t>(recovered.actor);
    auto effective = registry().effectiveFor(actorId);
    mergeAutoConfig(recovered.actor, effective);
    if (!effective.slowfall.active && !effective.climbing.active && !effective.groundedWalk.active) {
        restoreActorAnimationSpeed(recovered.actor);
        return false;
    }

    if (!tes::actorPassesAvailabilityGate(recovered.actor)) {
        restoreActorAnimationSpeed(recovered.actor);
        registry().clearActor(actorId);
        return false;
    }

    if (effective.slowfall.active) {
        applySlowfall(proxy, effective.slowfall);
    }
    if (effective.climbing.active) {
        applyClimbing(proxy, recovered.actor, effective.climbing);
    }
    bool changed = effective.slowfall.active || effective.climbing.active;
    if (effective.groundedWalk.active) {
        changed = applyGroundedWalkSolvedVelocity(proxy, recovered.actor, effective.groundedWalk) || changed;
    }
    return changed;
}

bool applyDesiredVectorUpdate(tes::BhkCharacterController* rawProxy)
{
    tes::ProxyView proxy(rawProxy);
    if (!proxy.valid()) {
        return false;
    }

    tes::RecoveredActor recovered;
    if (!tes::recoverActorFromProxy(rawProxy, recovered)) {
        return false;
    }

    const auto actorId = reinterpret_cast<std::uintptr_t>(recovered.actor);
    auto effective = registry().effectiveFor(actorId);
    mergeAutoConfig(recovered.actor, effective);
    if (!effective.groundedWalk.active && !effective.jump.active) {
        restoreActorAnimationSpeed(recovered.actor);
        return false;
    }

    bool changed = false;
    if (effective.jump.active) {
        changed = applyJumpImpulse(proxy, effective.jump) || changed;
    }

    if (!effective.groundedWalk.active) {
        restoreActorAnimationSpeed(recovered.actor);
        return changed;
    }

    if (!tes::actorPassesAvailabilityGate(recovered.actor)) {
        restoreActorAnimationSpeed(recovered.actor);
        registry().clearActor(actorId);
        return changed;
    }

    const bool groundedChanged = applyGroundedWalkDesiredVector(proxy, recovered.actor, effective.groundedWalk);
    if (!groundedChanged) {
        restoreActorAnimationSpeed(recovered.actor);
    }
    changed = groundedChanged || changed;
    return changed;
}

void onPostStateUpdate(tes::BhkCharacterController* rawProxy)
{
    (void)applyPostStateUpdate(rawProxy);
}

void onPostStateFinalWriteback(tes::BhkCharacterController* rawProxy)
{
    if (applyPostStateUpdate(rawProxy)) {
        tes::writeProxyVelocityToCollisionObject(rawProxy);
    }
}

void onDesiredVectorReady(tes::BhkCharacterController* rawProxy)
{
    (void)applyDesiredVectorUpdate(rawProxy);
}

bool onFallImpactGuard(tes::BhkCharacterController* rawProxy, tes::Actor* actor)
{
    if (!rawProxy || !actor) {
        return false;
    }

    const auto effective = registry().effectiveFor(reinterpret_cast<std::uintptr_t>(actor));
    if (!effective.slowfall.active && !effective.climbing.active) {
        return false;
    }

    tes::ProxyView proxy(rawProxy);
    proxy.flags() &= ~tes::kFlag_FallImpactPending;
    proxy.fallTimer() = 0.0f;
    return true;
}

} // namespace legstuff
