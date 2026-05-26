#pragma once

#include <cstddef>
#include <cstdint>

namespace legstuff::tes {

using UInt32 = std::uint32_t;
using SInt32 = std::int32_t;

struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct Ref;
struct Actor;
struct ActorAnimData;
struct BhkCharacterController;
struct NiAVObject;
struct TESObjectCELL;

enum CharacterState : UInt32 {
    kState_OnGround = 0,
    kState_Jumping = 1,
    kState_InAir = 2,
    kState_Flying = 4,
    kState_Swimming = 5,
    kState_Projectile = 6,
    kState_TransitionSentinel = 0x0B,
};

enum ControllerFlags : UInt32 {
    kFlag_FallImpactPending = 0x80,
    kFlag_Grounded = 0x100,
    kFlag_SupportingContact = 0x200,
    kFlag_NearGround = 0x400,
    kFlag_SitSleepSpecial = 0x800,
    kFlag_GravitySuppressedMask = 0x1800,
    kFlag_JumpTransition = 0x2000,
    kFlag_InternalCollisionUpdate = 0x10000,
};

enum SupportStatus : SInt32 {
    kSupport_None = 0,
    kSupport_ContactRejected = 1,
    kSupport_AcceptedGround = 2,
};

enum MovementFlags : UInt32 {
    kMoveFlag_Forward = 0x0001,
    kMoveFlag_Backward = 0x0002,
    kMoveFlag_Left = 0x0004,
    kMoveFlag_Right = 0x0008,
    kMoveFlag_DirectionMask = kMoveFlag_Forward | kMoveFlag_Backward | kMoveFlag_Left | kMoveFlag_Right,
    kMoveFlag_WalkIntent = 0x0100,
    kMoveFlag_RunIntent = 0x0200,
    kMoveFlag_Sneak = 0x0400,
    kMoveFlag_Swimming = 0x0800,
    kMoveFlag_FlySpeedPath = 0x2000,
};

enum class GroundMovementMode : UInt32 {
    None = 0,
    Walk = 1,
    Run = 2,
    SwimWalk = 3,
    SwimRun = 4,
};

template <class T>
inline T& field(void* base, std::size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

template <class T>
inline const T& field(const void* base, std::size_t offset)
{
    return *reinterpret_cast<const T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

template <class Fn>
inline Fn vfunc(void* object, std::size_t byteOffset)
{
    auto* vtbl = *reinterpret_cast<std::uintptr_t**>(object);
    return reinterpret_cast<Fn>(vtbl[byteOffset / sizeof(std::uintptr_t)]);
}

struct ProxyView {
    explicit ProxyView(BhkCharacterController* in) : raw(reinterpret_cast<std::uint8_t*>(in)) {}

    bool valid() const { return raw != nullptr; }

    UInt32& flags() const { return field<UInt32>(raw, 0x1F4); }
    UInt32& activeStateId() const { return field<UInt32>(raw, 0x1EC); }
    UInt32& pendingStateId() const { return field<UInt32>(raw, 0x2A0); }
    UInt32 effectiveStateId() const
    {
        const UInt32 pending = pendingStateId();
        return pending != kState_TransitionSentinel ? pending : activeStateId();
    }
    UInt32& stateId() const { return pendingStateId(); }
    float& desiredX() const { return field<float>(raw, 0x290); }
    float& desiredY() const { return field<float>(raw, 0x294); }
    float& desiredZ() const { return field<float>(raw, 0x298); }
    float& velocityX() const { return field<float>(raw, 0x2E0); }
    float& velocityY() const { return field<float>(raw, 0x2E4); }
    float& velocityZ() const { return field<float>(raw, 0x2E8); }
    float& jumpImpulse() const { return field<float>(raw, 0x31C); }
    std::uint8_t& supportGate() const { return field<std::uint8_t>(raw, 0x250); }
    SInt32& supportStatus() const { return field<SInt32>(raw, 0x260); }
    NiPoint3& supportNormal() const { return field<NiPoint3>(raw, 0x270); }
    NiPoint3& supportVector() const { return field<NiPoint3>(raw, 0x280); }
    float& supportEndpointHeight0() const { return field<float>(raw, 0x240); }
    float& supportEndpointHeight1() const { return field<float>(raw, 0x244); }
    float& supportProbeDistance() const { return field<float>(raw, 0x30C); }
    float& supportSlopeAngle() const { return field<float>(raw, 0x32C); }
    float& supportSlopeResponse() const { return field<float>(raw, 0x330); }
    float& capsuleHeight() const { return field<float>(raw, 0x3A4); }
    float& fallTimer() const { return field<float>(raw, 0x320); }
    void* metadata() const { return field<void*>(raw, 0x364); }
    void* contactArray() const { return field<void*>(raw, 0x3BC); }
    SInt32 contactCount() const { return field<SInt32>(raw, 0x3C0); }

    std::uint8_t* raw;
};

struct RecoveredActor {
    Actor* actor = nullptr;
    Ref* ref = nullptr;
};

struct ActorAnimDataView {
    explicit ActorAnimDataView(ActorAnimData* in) : raw(reinterpret_cast<std::uint8_t*>(in)) {}

    bool valid() const { return raw != nullptr; }

    void* primarySequence() const { return field<void*>(raw, 0xA0); }
    void* secondarySequence() const { return field<void*>(raw, 0xAC); }
    float& primaryPlaybackScale() const { return field<float>(raw, 0xBC); }
    float& secondaryPlaybackScale() const { return field<float>(raw, 0xC0); }

    std::uint8_t* raw;
};

bool recoverActorFromProxy(BhkCharacterController* proxy, RecoveredActor& out);
bool actorPassesAvailabilityGate(Actor* actor);
Actor* playerRef();
bool isPlayerActor(Actor* actor);
ActorAnimData* getActorAnimData(Actor* actor, bool thirdPerson);
SInt32 actorValue(Actor* actor, UInt32 actorValue);
float actorValueFloat(Actor* actor, UInt32 actorValue);
float actorCurrentEncumbrance(Actor* actor);
float actorNormalizedEncumbrance(Actor* actor);
bool actorIsCreature(Actor* actor);
bool actorCreatureSpeedAffectsMovement(Actor* actor);
bool actorIsSneaking(Actor* actor);
UInt32 actorMovementFlags(Actor* actor);
float actorVanillaMovementSpeed(Actor* actor);
float actorOpenMWGroundMovementSpeed(Actor* actor, GroundMovementMode mode);
float actorOpenMWGroundMovementScale(Actor* actor, GroundMovementMode mode);
GroundMovementMode actorMovementModeFromFlags(UInt32 flags, bool requireDirection, bool includeSwimming);
GroundMovementMode actorGroundMovementModeFromFlags(UInt32 flags, bool requireDirection);
GroundMovementMode actorGroundMovementMode(Actor* actor);
bool actorHasVanillaWalkIntent(Actor* actor);
bool movementModeIsSwimming(GroundMovementMode mode);
bool isActor(void* maybeRef);
BhkCharacterController* getCharProxy(void* mobileObject);
void writeProxyVelocityToCollisionObject(BhkCharacterController* proxy);
UInt32 collisionFilterInfo(BhkCharacterController* proxy);
NiAVObject* resolveHitObject(void* rootCollidable);
Ref* refFromNiObject(NiAVObject* object);
TESObjectCELL* parentCell(Ref* ref);
bool cellIsInterior(TESObjectCELL* cell);
void* worldForActor(Actor* actor);
NiPoint3 actorPosition(Actor* actor);
float actorVerticalExtent(Actor* actor);
float controllerRadiusWorld(BhkCharacterController* proxy);
NiPoint3 controllerUpVector(BhkCharacterController* proxy);

} // namespace legstuff::tes
