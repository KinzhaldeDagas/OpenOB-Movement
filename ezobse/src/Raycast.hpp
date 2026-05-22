#pragma once

#include "Oblivion.hpp"

#include <cstdint>

namespace legstuff::tes {

struct alignas(16) BhkWorldRayCastData {
    std::uint8_t bytes[0x80] = {};
};
static_assert(sizeof(BhkWorldRayCastData) == 0x80);
static_assert(alignof(BhkWorldRayCastData) == 0x10);

struct RaycastHit {
    bool hit = false;
    NiPoint3 normal = {};
    float fraction = 1.0f;
    void* rootCollidable = nullptr;
    NiAVObject* object = nullptr;
    Ref* owner = nullptr;
};

void configureMovementProbeLayer();
bool castMovementRay(
    Actor* actor,
    BhkCharacterController* proxy,
    const NiPoint3& fromWorld,
    const NiPoint3& toWorld,
    RaycastHit& out,
    UInt32 layer = 0x1C);
bool movementRayIsClear(
    Actor* actor,
    BhkCharacterController* proxy,
    const NiPoint3& fromWorld,
    const NiPoint3& toWorld,
    UInt32 layer = 0x1C);
bool castForwardMovementRay(Actor* actor, BhkCharacterController* proxy, RaycastHit& out);
bool isClimbableWorldHit(
    Actor* actor,
    BhkCharacterController* proxy,
    const RaycastHit& hit,
    float maxAbsVerticalDot = 0.35f);

} // namespace legstuff::tes
