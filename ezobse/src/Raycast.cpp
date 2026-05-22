#include "Raycast.hpp"

#include "Addresses.hpp"

#include <cmath>

namespace legstuff::tes {
namespace {

using RayCastDataInitFn = BhkWorldRayCastData* (__thiscall*)(BhkWorldRayCastData*);
using RayCastSetPointFn = NiPoint3* (__thiscall*)(BhkWorldRayCastData*, const NiPoint3*);
using WorldRayCastFn = bool(__thiscall*)(void*, BhkWorldRayCastData*);
using SetLayerInteractionFn = int(__cdecl*)(int, int, char);

template <class T>
T& rayField(BhkWorldRayCastData& data, std::size_t offset)
{
    return field<T>(data.bytes, offset);
}

template <class T>
const T& rayField(const BhkWorldRayCastData& data, std::size_t offset)
{
    return field<T>(data.bytes, offset);
}

BhkWorldRayCastData& initRayData(BhkWorldRayCastData& data)
{
    auto fn = reinterpret_cast<RayCastDataInitFn>(addr::kRayCastDataInit);
    fn(&data);
    return data;
}

void setRayFrom(BhkWorldRayCastData& data, const NiPoint3& point)
{
    auto fn = reinterpret_cast<RayCastSetPointFn>(addr::kRayCastSetFrom);
    fn(&data, &point);
}

void setRayTo(BhkWorldRayCastData& data, const NiPoint3& point)
{
    auto fn = reinterpret_cast<RayCastSetPointFn>(addr::kRayCastSetTo);
    fn(&data, &point);
}

bool castInWorld(void* world, BhkWorldRayCastData& data)
{
    if (!world) {
        return false;
    }
    auto fn = vfunc<WorldRayCastFn>(world, 0x88);
    return fn(world, &data);
}

void setLayerInteraction(int probeLayer, int otherLayer, bool enabled)
{
    auto fn = reinterpret_cast<SetLayerInteractionFn>(addr::kSetLayerInteraction);
    fn(probeLayer, otherLayer, enabled ? 1 : 0);
}

bool horizontalDesiredDirection(BhkCharacterController* proxy, NiPoint3& out)
{
    ProxyView view(proxy);
    if (!view.valid()) {
        return false;
    }

    const float x = view.desiredX();
    const float y = view.desiredY();
    const float lenSq = x * x + y * y;
    if (lenSq <= 0.0001f) {
        return false;
    }

    const float invLen = 1.0f / std::sqrt(lenSq);
    out.x = x * invLen;
    out.y = y * invLen;
    out.z = 0.0f;
    return true;
}

} // namespace

void configureMovementProbeLayer()
{
    // Mirrors 0x69A490's layer 0x1C movement obstruction mask. Other TES4
    // paths also rewrite layer 0x1C, so reassert this before each movement ray.
    constexpr int kLayer = 0x1C;
    constexpr int kEnabledLayers[] = {1, 0x13, 2, 9, 0x0D, 0x0E, 0x11};
    constexpr int kDisabledLayers[] = {
        3, 4, 5, 6, 7, 8, 0x0A, 0x0B, 0x0C, 0x0F, 0x10, 0x12,
        0x14, 0x15, 0x18, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F};

    for (int layer : kEnabledLayers) {
        setLayerInteraction(kLayer, layer, true);
    }
    for (int layer : kDisabledLayers) {
        setLayerInteraction(kLayer, layer, false);
    }
}

bool castMovementRay(
    Actor* actor,
    BhkCharacterController* proxy,
    const NiPoint3& fromWorld,
    const NiPoint3& toWorld,
    RaycastHit& out,
    UInt32 layer)
{
    out = {};
    if (!actor || !proxy) {
        return false;
    }

    auto* world = worldForActor(actor);
    if (!world) {
        return false;
    }

    if (layer == 0x1C) {
        configureMovementProbeLayer();
    }

    BhkWorldRayCastData data;
    initRayData(data);
    rayField<UInt32>(data, 0x24) = (collisionFilterInfo(proxy) & 0xFFFF0000u) | (layer & 0xFFFFu);
    setRayFrom(data, fromWorld);
    setRayTo(data, toWorld);

    if (!castInWorld(world, data)) {
        return false;
    }

    out.hit = true;
    out.normal.x = rayField<float>(data, 0x30);
    out.normal.y = rayField<float>(data, 0x34);
    out.normal.z = rayField<float>(data, 0x38);
    out.fraction = rayField<float>(data, 0x44);
    out.rootCollidable = rayField<void*>(data, 0x50);
    out.object = resolveHitObject(out.rootCollidable);
    out.owner = refFromNiObject(out.object);
    return true;
}

bool movementRayIsClear(
    Actor* actor,
    BhkCharacterController* proxy,
    const NiPoint3& fromWorld,
    const NiPoint3& toWorld,
    UInt32 layer)
{
    RaycastHit hit;
    return !castMovementRay(actor, proxy, fromWorld, toWorld, hit, layer);
}

bool castForwardMovementRay(Actor* actor, BhkCharacterController* proxy, RaycastHit& out)
{
    out = {};

    NiPoint3 direction{};
    if (!horizontalDesiredDirection(proxy, direction)) {
        return false;
    }

    const float radiusWorld = controllerRadiusWorld(proxy);
    const float distance = radiusWorld + radiusWorld;
    if (!std::isfinite(distance) || distance <= 0.0f) {
        return false;
    }

    NiPoint3 from = actorPosition(actor);
    const float height = actorVerticalExtent(actor) * 0.5f;
    if (std::isfinite(height) && height > 0.0f) {
        from.z += height;
    }

    NiPoint3 to = from;
    to.x += direction.x * distance;
    to.y += direction.y * distance;
    return castMovementRay(actor, proxy, from, to, out, 0x1C);
}

bool isClimbableWorldHit(Actor* actor, BhkCharacterController* proxy, const RaycastHit& hit, float maxAbsVerticalDot)
{
    if (!hit.hit || hit.fraction < 0.0f || hit.fraction >= 1.0f) {
        return false;
    }

    const float nx = hit.normal.x;
    const float ny = hit.normal.y;
    const float nz = hit.normal.z;
    const float lenSq = nx * nx + ny * ny + nz * nz;
    if (lenSq < 0.25f || lenSq > 4.0f) {
        return false;
    }

    const NiPoint3 up = controllerUpVector(proxy);
    const float verticalDot = nx * up.x + ny * up.y + nz * up.z;
    if (std::fabs(verticalDot) > maxAbsVerticalDot) {
        return false;
    }

    if (!hit.owner) {
        return true;
    }

    if (hit.owner == reinterpret_cast<Ref*>(actor)) {
        return false;
    }

    return !isActor(hit.owner);
}

} // namespace legstuff::tes
