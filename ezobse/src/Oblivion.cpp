#include "Oblivion.hpp"

#include "Addresses.hpp"
#include "RuntimeConfig.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>

namespace legstuff::tes {

namespace {

using GetCharProxyFn = BhkCharacterController* (__thiscall*)(void*);
using ResolveHitObjectFn = NiAVObject* (__cdecl*)(void*);
using RefFromNiObjectFn = Ref* (__cdecl*)(NiAVObject*);
using GetParentCellFn = TESObjectCELL* (__thiscall*)(void*);
using CellIsInteriorFn = bool(__thiscall*)(TESObjectCELL*);
using InteriorWorldFromExtraDataFn = void* (__thiscall*)(void*);
using GetPositionFn = NiPoint3* (__thiscall*)(void*);
using ActorVerticalExtentFn = double(__thiscall*)(void*);
using ActorCurrentEncumbranceFn = double(__thiscall*)(Actor*);
using ActorIsCreatureFn = bool(__thiscall*)(Actor*);
using ActorMovementSpeedSelectorFn = double(__thiscall*)(Actor*);
using ControllerRadiusFn = double(__thiscall*)(BhkCharacterController*);
using WriteVelocityFn = void* (__thiscall*)(void*, void*);
using ControllerContextFn = void* (__thiscall*)(BhkCharacterController*);
using PlayerGetAnimDataFn = ActorAnimData* (__thiscall*)(Actor*, char);
using ActorValueFn = SInt32(__thiscall*)(Actor*, UInt32);
using ActorValueFloatFn = float(__thiscall*)(Actor*, UInt32);
using GetBaseFormFn = void* (__thiscall*)(void*);
using GetEditorNameFn = const char* (__thiscall*)(void*);

constexpr UInt32 kActorValueSpeed = 4;
constexpr UInt32 kActorValueEncumbrance = 11;
constexpr UInt32 kActorValueAthletics = 13;
constexpr float kOpenMWMinWalkSpeed = 100.0f;
constexpr float kOpenMWMaxWalkSpeed = 200.0f;
constexpr float kOpenMWMinWalkSpeedCreature = 5.0f;
constexpr float kOpenMWMaxWalkSpeedCreature = 300.0f;
constexpr float kOpenMWEncumberedMoveEffect = 0.3f;
constexpr float kOpenMWSneakSpeedMultiplier = 0.75f;
constexpr float kOpenMWAthleticsRunBonus = 1.0f;
constexpr float kOpenMWBaseRunMultiplier = 1.75f;
constexpr float kOpenMWStrafeMultiplier = 0.75f;
constexpr float kOpenMWSwimRunBase = 0.5f;
constexpr float kOpenMWSwimRunAthleticsMult = 0.1f;
constexpr std::size_t kTESObjectREFRGetBaseFormVtableOffset = 0x170;
constexpr std::size_t kTESFormGetEditorNameVtableOffset = 0xD4;

enum class CreatureSpeedGroup {
    Other,
    Wolf,
    Deer,
    Horse,
};

bool callBoolNoArg(void* object, std::size_t vtblOffset)
{
    if (!object) {
        return false;
    }
    using Fn = bool(__thiscall*)(void*);
    return vfunc<Fn>(object, vtblOffset)(object);
}

bool callBoolUInt(void* object, std::size_t vtblOffset, UInt32 arg)
{
    if (!object) {
        return false;
    }
    using Fn = bool(__thiscall*)(void*, UInt32);
    return vfunc<Fn>(object, vtblOffset)(object, arg);
}

void* callPtrNoArg(void* object, std::size_t vtblOffset)
{
    if (!object) {
        return nullptr;
    }
    using Fn = void* (__thiscall*)(void*);
    return vfunc<Fn>(object, vtblOffset)(object);
}

SInt32 callIntNoArg(void* object, std::size_t vtblOffset)
{
    if (!object) {
        return -1;
    }
    using Fn = SInt32(__thiscall*)(void*);
    return vfunc<Fn>(object, vtblOffset)(object);
}

void* processOf(void* actor)
{
    return actor ? field<void*>(actor, 0x58) : nullptr;
}

bool lookupMetadataKey(void* metadata, UInt32 key, std::uintptr_t& value)
{
    if (!metadata) {
        return false;
    }

    auto* map = field<std::uint8_t*>(metadata, 0x08);
    if (!map) {
        return false;
    }

    auto* entries = field<std::uint8_t*>(map, 0x44);
    const auto count = field<SInt32>(map, 0x48);
    if (!entries || count <= 0 || count > 0x1000) {
        return false;
    }

    for (SInt32 i = 0; i < count; ++i) {
        auto* entry = entries + (i * 0x10);
        if (field<UInt32>(entry, 0x00) == key) {
            value = field<std::uintptr_t>(entry, 0x08);
            return value != 0;
        }
    }

    return false;
}

bool actorIsOpenMWStrafing(UInt32 flags)
{
    const bool side = (flags & (kMoveFlag_Left | kMoveFlag_Right)) != 0;
    const bool forwardBack = (flags & (kMoveFlag_Forward | kMoveFlag_Backward)) != 0;
    return side && !forwardBack;
}

bool asciiContainsIgnoreCase(const char* text, const char* needle)
{
    if (!text || !needle || !needle[0]) {
        return false;
    }

    for (const char* start = text; *start; ++start) {
        const char* a = start;
        const char* b = needle;
        while (*a && *b) {
            const auto ca = static_cast<unsigned char>(*a);
            const auto cb = static_cast<unsigned char>(*b);
            if (std::tolower(ca) != std::tolower(cb)) {
                break;
            }
            ++a;
            ++b;
        }
        if (!*b) {
            return true;
        }
    }

    return false;
}

void* actorBaseForm(Actor* actor)
{
    if (!actor) {
        return nullptr;
    }
    return vfunc<GetBaseFormFn>(actor, kTESObjectREFRGetBaseFormVtableOffset)(actor);
}

const char* formEditorName(void* form)
{
    if (!form) {
        return nullptr;
    }
    return vfunc<GetEditorNameFn>(form, kTESFormGetEditorNameVtableOffset)(form);
}

CreatureSpeedGroup creatureSpeedGroup(Actor* actor)
{
    const char* editorName = formEditorName(actorBaseForm(actor));
    if (!editorName || !editorName[0]) {
        return CreatureSpeedGroup::Other;
    }

    if (asciiContainsIgnoreCase(editorName, "wolf")) {
        return CreatureSpeedGroup::Wolf;
    }
    if (asciiContainsIgnoreCase(editorName, "deer")) {
        return CreatureSpeedGroup::Deer;
    }
    if (asciiContainsIgnoreCase(editorName, "horse")) {
        return CreatureSpeedGroup::Horse;
    }

    return CreatureSpeedGroup::Other;
}

} // namespace

BhkCharacterController* getCharProxy(void* mobileObject)
{
    if (!mobileObject) {
        return nullptr;
    }
    auto fn = reinterpret_cast<GetCharProxyFn>(addr::kMobileObjectGetCharProxy);
    return fn(mobileObject);
}

void writeProxyVelocityToCollisionObject(BhkCharacterController* proxy)
{
    if (!proxy) {
        return;
    }

    ProxyView view(proxy);
    void* collisionObject = field<void*>(view.raw, 0x8);
    if (!collisionObject) {
        return;
    }

    auto fn = reinterpret_cast<WriteVelocityFn>(addr::kWriteVelocityToCollisionObject);
    fn(collisionObject, view.raw + 0x2E0);
}

UInt32 collisionFilterInfo(BhkCharacterController* proxy)
{
    ProxyView view(proxy);
    if (!view.valid() || !view.metadata()) {
        return 0;
    }

    auto* map = field<std::uint8_t*>(view.metadata(), 0x08);
    if (!map) {
        return 0;
    }

    // 0x57E270 reads proxy+0x364 -> +8 -> +0x14 -> +0x1C.
    return field<UInt32>(map, 0x30);
}

NiAVObject* resolveHitObject(void* rootCollidable)
{
    if (!rootCollidable) {
        return nullptr;
    }
    auto fn = reinterpret_cast<ResolveHitObjectFn>(addr::kResolveHitObject);
    return fn(rootCollidable);
}

Ref* refFromNiObject(NiAVObject* object)
{
    if (!object) {
        return nullptr;
    }
    auto fn = reinterpret_cast<RefFromNiObjectFn>(addr::kNiObjectToRef);
    return fn(object);
}

TESObjectCELL* parentCell(Ref* ref)
{
    if (!ref) {
        return nullptr;
    }
    auto fn = reinterpret_cast<GetParentCellFn>(addr::kGetParentCell);
    return fn(ref);
}

bool cellIsInterior(TESObjectCELL* cell)
{
    if (!cell) {
        return false;
    }
    auto fn = reinterpret_cast<CellIsInteriorFn>(addr::kCellIsInterior);
    return fn(cell);
}

void* worldForActor(Actor* actor)
{
    auto* cell = parentCell(reinterpret_cast<Ref*>(actor));
    if (!cell) {
        return nullptr;
    }

    if (cellIsInterior(cell)) {
        auto fn = reinterpret_cast<InteriorWorldFromExtraDataFn>(addr::kInteriorCellWorldFromExtraData);
        return fn(reinterpret_cast<std::uint8_t*>(cell) + 0x28);
    }

    return *reinterpret_cast<void**>(addr::kBhkWorldMGlobal);
}

NiPoint3 actorPosition(Actor* actor)
{
    NiPoint3 result{};
    if (!actor) {
        return result;
    }

    auto* pos = vfunc<GetPositionFn>(actor, 0x174)(actor);
    if (pos) {
        result = *pos;
    }
    return result;
}

float actorVerticalExtent(Actor* actor)
{
    if (!actor) {
        return 0.0f;
    }

    auto fn = reinterpret_cast<ActorVerticalExtentFn>(addr::kActorVerticalExtent);
    return static_cast<float>(fn(actor));
}

float controllerRadiusWorld(BhkCharacterController* proxy)
{
    if (!proxy) {
        return 0.0f;
    }

    auto fn = reinterpret_cast<ControllerRadiusFn>(addr::kControllerRadius);
    const double havokRadius = fn(proxy);
    const double havokToWorld = *reinterpret_cast<const double*>(addr::kHavokToWorldScale);
    return static_cast<float>(havokRadius * havokToWorld);
}

NiPoint3 controllerUpVector(BhkCharacterController* proxy)
{
    NiPoint3 fallback{0.0f, 0.0f, 1.0f};
    if (!proxy) {
        return fallback;
    }

    auto fn = vfunc<ControllerContextFn>(proxy, 0x58);
    void* context = fn(proxy);
    if (!context) {
        return fallback;
    }

    NiPoint3 up = field<NiPoint3>(context, 0x20);
    const float lenSq = up.x * up.x + up.y * up.y + up.z * up.z;
    if (lenSq < 0.25f || lenSq > 4.0f) {
        return fallback;
    }
    const float invLen = 1.0f / std::sqrt(lenSq);
    up.x *= invLen;
    up.y *= invLen;
    up.z *= invLen;
    return up;
}

bool isActor(void* maybeRef)
{
    // TESObjectREFR/MobileObject vtable +0x190 is IsActor in MobileObject::Move.
    return callBoolNoArg(maybeRef, 0x190);
}

bool recoverActorFromProxy(BhkCharacterController* proxy, RecoveredActor& out)
{
    out = {};
    ProxyView view(proxy);
    if (!view.valid()) {
        return false;
    }

    std::uintptr_t owner = 0;
    if (!lookupMetadataKey(view.metadata(), 0x3E8, owner)) {
        return false;
    }

    if (!isActor(reinterpret_cast<void*>(owner))) {
        return false;
    }

    auto* ownerProxy = getCharProxy(reinterpret_cast<void*>(owner));
    if (ownerProxy != proxy) {
        return false;
    }

    out.actor = reinterpret_cast<Actor*>(owner);
    out.ref = reinterpret_cast<Ref*>(owner);
    return true;
}

bool actorPassesAvailabilityGate(Actor* actor)
{
    if (!actor) {
        return false;
    }

    // MobileObject::Move uses IsDead(this, 1) through vtable +0x198.
    if (callBoolUInt(actor, 0x198, 1)) {
        return false;
    }

    void* process = processOf(actor);
    if (!process) {
        return false;
    }

    // Player/action gates use process GetSitSleepState at +0x36C. Any nonzero
    // sit/sleep state is unsafe for climb start; state 4 plus GetMountedHorse is mounted.
    if (callIntNoArg(process, 0x36C) != 0) {
        return false;
    }

    // Actor vtable +0x380 is GetMountedHorse in the observed paths.
    if (callPtrNoArg(actor, 0x380)) {
        return false;
    }

    // TESObjectREFR vtable +0x19C is GetKnockedState in Player_OnInput.
    if (callIntNoArg(actor, 0x19C) != 0) {
        return false;
    }

    // Actor_GetCurrentAction equivalent: process vtable +0x2D0.
    // Action 6 is blocking; Player_OnInput treats it as a special branch.
    const SInt32 action = callIntNoArg(process, 0x2D0);
    if (action == 6 || action == 8 || action == 9 || (action >= 2 && action <= 5)) {
        return false;
    }

    return true;
}

Actor* playerRef()
{
    return *reinterpret_cast<Actor**>(addr::kPlayerRef);
}

bool isPlayerActor(Actor* actor)
{
    return actor && actor == playerRef();
}

ActorAnimData* getActorAnimData(Actor* actor, bool thirdPerson)
{
    if (!actor) {
        return nullptr;
    }

    if (isPlayerActor(actor)) {
        auto fn = reinterpret_cast<PlayerGetAnimDataFn>(addr::kPlayerGetAnimData);
        return fn(actor, thirdPerson ? 1 : 0);
    }

    using ActorGetAnimDataFn = ActorAnimData* (__thiscall*)(Actor*);
    return vfunc<ActorGetAnimDataFn>(actor, 0x164)(actor);
}

SInt32 actorValue(Actor* actor, UInt32 actorValue)
{
    if (!actor) {
        return 0;
    }

    // IDA walk/run speed code calls Actor vtable +0x284 with Speed (4);
    // xOBSE names this current cumulative actor value.
    return vfunc<ActorValueFn>(actor, 0x284)(actor, actorValue);
}

float actorValueFloat(Actor* actor, UInt32 actorValue)
{
    if (!actor) {
        return 0.0f;
    }

    // IDA's current encumbrance helper calls Actor vtable +0x288 for AV 0x0B.
    const float value = vfunc<ActorValueFloatFn>(actor, 0x288)(actor, actorValue);
    return std::isfinite(value) ? value : 0.0f;
}

float actorCurrentEncumbrance(Actor* actor)
{
    if (!actor) {
        return 0.0f;
    }

    auto fn = reinterpret_cast<ActorCurrentEncumbranceFn>(addr::kActorCurrentEncumbrance);
    const double value = fn(actor);
    if (!std::isfinite(value) || value <= 0.0) {
        return 0.0f;
    }
    return static_cast<float>(value);
}

float actorNormalizedEncumbrance(Actor* actor)
{
    const float current = actorCurrentEncumbrance(actor);
    if (current <= 0.0f) {
        return 0.0f;
    }

    const float capacity = actorValueFloat(actor, kActorValueEncumbrance);
    if (!std::isfinite(capacity) || capacity <= 0.0f) {
        return 1.000001f;
    }

    return current / capacity;
}

bool actorIsCreature(Actor* actor)
{
    if (!actor) {
        return false;
    }

    auto fn = reinterpret_cast<ActorIsCreatureFn>(addr::kActorIsCreature);
    return fn(actor);
}

bool actorCreatureSpeedAffectsMovement(Actor* actor)
{
    if (!actor || !actorIsCreature(actor)) {
        return true;
    }

    const RuntimeConfig& config = legstuff::runtimeConfig();
    if (!config.creatureSpeedEnabled) {
        return false;
    }

    switch (creatureSpeedGroup(actor)) {
    case CreatureSpeedGroup::Wolf:
        return config.wolfSpeedAffectsMovement;
    case CreatureSpeedGroup::Deer:
        return config.deerSpeedAffectsMovement;
    case CreatureSpeedGroup::Horse:
        return config.horseSpeedAffectsMovement;
    case CreatureSpeedGroup::Other:
    default:
        return true;
    }
}

bool actorIsSneaking(Actor* actor)
{
    const UInt32 flags = actorMovementFlags(actor);
    return (flags & kMoveFlag_Sneak) != 0 && (flags & kMoveFlag_Swimming) == 0;
}

UInt32 actorMovementFlags(Actor* actor)
{
    void* process = processOf(actor);
    if (!process) {
        return 0;
    }

    // HighProcess vtable +0x2C0 returns the movement flag word at process+0x1FC.
    using GetMovementFlagsFn = std::uint16_t(__thiscall*)(void*);
    return vfunc<GetMovementFlagsFn>(process, 0x2C0)(process);
}

float actorVanillaMovementSpeed(Actor* actor)
{
    if (!actor || !processOf(actor)) {
        return 0.0f;
    }

    auto fn = reinterpret_cast<ActorMovementSpeedSelectorFn>(addr::kActorMovementSpeedSelector);
    const double speed = fn(actor);
    if (!std::isfinite(speed) || speed <= 0.0) {
        return 0.0f;
    }
    return static_cast<float>(speed);
}

float actorOpenMWGroundMovementSpeed(Actor* actor, GroundMovementMode mode)
{
    if (!actor || mode == GroundMovementMode::None) {
        return 0.0f;
    }

    const bool creature = actorIsCreature(actor);
    if (creature && !actorCreatureSpeedAffectsMovement(actor)) {
        return actorVanillaMovementSpeed(actor);
    }

    const float speedValue = std::max(0.0f, static_cast<float>(actorValue(actor, kActorValueSpeed)));
    const float normalizedEncumbrance = actorNormalizedEncumbrance(actor);
    if (std::isfinite(normalizedEncumbrance) && normalizedEncumbrance > 1.0f) {
        return 0.0f;
    }

    const bool swimming = movementModeIsSwimming(mode);
    const bool running = mode == GroundMovementMode::Run || mode == GroundMovementMode::SwimRun;
    const UInt32 movementFlags = actorMovementFlags(actor);
    const bool sneaking = actorIsSneaking(actor);
    float movementSpeed = 0.0f;

    if (creature) {
        movementSpeed = kOpenMWMinWalkSpeedCreature
            + 0.01f * speedValue * (kOpenMWMaxWalkSpeedCreature - kOpenMWMinWalkSpeedCreature);
        movementSpeed = std::max(0.0f, movementSpeed);
    } else {
        float walkSpeed = std::max(
            0.0f,
            kOpenMWMinWalkSpeed + 0.01f * speedValue * (kOpenMWMaxWalkSpeed - kOpenMWMinWalkSpeed));
        if (std::isfinite(normalizedEncumbrance) && normalizedEncumbrance > 0.0f) {
            walkSpeed *= 1.0f - kOpenMWEncumberedMoveEffect * normalizedEncumbrance;
            walkSpeed = std::max(0.0f, walkSpeed);
        }
        if (sneaking) {
            walkSpeed *= kOpenMWSneakSpeedMultiplier;
        }

        movementSpeed = walkSpeed;
        if (running && (!sneaking || swimming)) {
            const float athletics = std::max(0.0f, static_cast<float>(actorValue(actor, kActorValueAthletics)));
            movementSpeed *= 0.01f * athletics * kOpenMWAthleticsRunBonus + kOpenMWBaseRunMultiplier;
        }
    }

    if (swimming) {
        const float athletics = std::max(0.0f, static_cast<float>(actorValue(actor, kActorValueAthletics)));
        movementSpeed *= kOpenMWSwimRunBase + 0.01f * athletics * kOpenMWSwimRunAthleticsMult;
    }
    if (actorIsOpenMWStrafing(movementFlags)) {
        movementSpeed *= kOpenMWStrafeMultiplier;
    }

    return std::max(0.0f, movementSpeed);
}

float actorOpenMWGroundMovementScale(Actor* actor, GroundMovementMode mode)
{
    const float vanillaSpeed = actorVanillaMovementSpeed(actor);
    const float openMWSpeed = actorOpenMWGroundMovementSpeed(actor, mode);
    if (!std::isfinite(vanillaSpeed) || vanillaSpeed <= 0.0f || !std::isfinite(openMWSpeed) || openMWSpeed < 0.0f) {
        return -1.0f;
    }

    return openMWSpeed / vanillaSpeed;
}

bool actorHasVanillaWalkIntent(Actor* actor)
{
    return actorGroundMovementMode(actor) == GroundMovementMode::Walk;
}

GroundMovementMode actorGroundMovementMode(Actor* actor)
{
    return actorGroundMovementModeFromFlags(actorMovementFlags(actor), true);
}

GroundMovementMode actorMovementModeFromFlags(UInt32 flags, bool requireDirection, bool includeSwimming)
{
    if ((requireDirection && (flags & kMoveFlag_DirectionMask) == 0) || (flags & kMoveFlag_FlySpeedPath) != 0) {
        return GroundMovementMode::None;
    }

    if ((flags & kMoveFlag_Swimming) != 0) {
        if (!includeSwimming) {
            return GroundMovementMode::None;
        }
        return (flags & kMoveFlag_RunIntent) != 0 ? GroundMovementMode::SwimRun : GroundMovementMode::SwimWalk;
    }

    if ((flags & kMoveFlag_RunIntent) != 0) {
        return GroundMovementMode::Run;
    }

    if ((flags & kMoveFlag_WalkIntent) != 0) {
        return GroundMovementMode::Walk;
    }

    // sub_5E65B0 falls through to ordinary walk speed when run/swim/fly
    // flags are absent. AI pathing can pass a nonzero vector with no low
    // direction bits, so the desired-vector hook uses that same default.
    if (!requireDirection) {
        return GroundMovementMode::Walk;
    }

    return GroundMovementMode::None;
}

GroundMovementMode actorGroundMovementModeFromFlags(UInt32 flags, bool requireDirection)
{
    return actorMovementModeFromFlags(flags, requireDirection, false);
}

bool movementModeIsSwimming(GroundMovementMode mode)
{
    return mode == GroundMovementMode::SwimWalk || mode == GroundMovementMode::SwimRun;
}

} // namespace legstuff::tes
