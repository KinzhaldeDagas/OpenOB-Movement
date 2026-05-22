#include "ObseCommands.hpp"

#include "Addresses.hpp"
#include "MovementDisciplines.hpp"
#include "RuntimeConfig.hpp"

#include <cmath>
#include <cstdio>

namespace legstuff {
namespace {

using ExtractArgsFn = bool(__cdecl*)(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::UInt32* opcodeOffsetPtr,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    ...);

constexpr obse::UInt32 kDaggersOpcodeBase = 0x7080;

obse::ParamInfo kParams_SetSlowfall[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"magnitude", obse::kParamType_Float, 0},
    {"terminal speed", obse::kParamType_Float, 0},
    {"flags", obse::kParamType_Integer, 0},
    {"source id", obse::kParamType_Integer, 0},
};

obse::ParamInfo kParams_ClearBySource[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"source id", obse::kParamType_Integer, 0},
};

obse::ParamInfo kParams_ActorOnly[] = {
    {"actor", obse::kParamType_Actor, 0},
};

obse::ParamInfo kParams_SetClimbing[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"magnitude", obse::kParamType_Float, 0},
    {"climb speed", obse::kParamType_Float, 0},
    {"flags", obse::kParamType_Integer, 0},
    {"source id", obse::kParamType_Integer, 0},
};

obse::ParamInfo kParams_SetGroundedWalk[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"magnitude", obse::kParamType_Float, 0},
    {"desired speed", obse::kParamType_Float, 0},
    {"flags", obse::kParamType_Integer, 0},
    {"source id", obse::kParamType_Integer, 0},
};

obse::ParamInfo kParams_SetGroundedSpeed[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"magnitude", obse::kParamType_Float, 0},
    {"walk desired speed", obse::kParamType_Float, 0},
    {"run desired speed", obse::kParamType_Float, 0},
    {"flags", obse::kParamType_Integer, 0},
    {"source id", obse::kParamType_Integer, 0},
};

obse::ParamInfo kParams_SetGroundedSpeedScale[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"magnitude", obse::kParamType_Float, 0},
    {"walk scale", obse::kParamType_Float, 0},
    {"run scale", obse::kParamType_Float, 0},
    {"flags", obse::kParamType_Integer, 0},
    {"source id", obse::kParamType_Integer, 0},
};

obse::ParamInfo kParams_SetJump[] = {
    {"actor", obse::kParamType_Actor, 0},
    {"magnitude", obse::kParamType_Float, 0},
    {"jump height scale", obse::kParamType_Float, 0},
    {"jump impulse cap", obse::kParamType_Float, 0},
    {"flags", obse::kParamType_Integer, 0},
    {"source id", obse::kParamType_Integer, 0},
};

bool extractArgs(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::UInt32* opcodeOffsetPtr,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    void* out0,
    void* out1 = nullptr,
    void* out2 = nullptr,
    void* out3 = nullptr,
    void* out4 = nullptr,
    void* out5 = nullptr)
{
    auto fn = reinterpret_cast<ExtractArgsFn>(addr::kScriptExtractArgs);
    return fn(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, out0, out1, out2, out3, out4, out5);
}

void clearResult(double* result)
{
    if (result) {
        *result = 0.0;
    }
}

void setSuccess(double* result)
{
    if (result) {
        *result = 1.0;
    }
}

float horizontalLength(float x, float y)
{
    const float lengthSq = x * x + y * y;
    if (!std::isfinite(lengthSq) || lengthSq <= 0.0f) {
        return 0.0f;
    }
    return std::sqrt(lengthSq);
}

tes::ProxyView proxyViewForActor(void* actor)
{
    return tes::ProxyView(tes::getCharProxy(actor));
}

void logCommandCall(const char* commandName, void* actor, unsigned sourceId)
{
    if (!runtimeConfig().debugLogCommandCalls) {
        return;
    }

    char message[192] = {};
    std::snprintf(
        message,
        sizeof(message),
        "command call %s actor=%p sourceId=%u",
        commandName ? commandName : "<unknown>",
        actor,
        sourceId);
    runtimeLog(message);
}

bool __cdecl Cmd_SetSlowfallDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    float magnitude = 0.0f;
    float terminalSpeed = 0.0f;
    obse::UInt32 flags = 0;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &magnitude, &terminalSpeed, &flags, &sourceId) &&
        commandSetSlowfall(actor, magnitude, terminalSpeed, flags, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_ClearSlowfallDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &sourceId) &&
        commandClearSlowfall(actor, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_SetClimbingDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    float magnitude = 0.0f;
    float climbSpeed = 0.0f;
    obse::UInt32 flags = 0;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &magnitude, &climbSpeed, &flags, &sourceId) &&
        commandSetClimbing(actor, magnitude, climbSpeed, flags, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_ClearClimbingDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &sourceId) &&
        commandClearClimbing(actor, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_SetGroundedWalkDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    float magnitude = 0.0f;
    float desiredSpeed = 0.0f;
    obse::UInt32 flags = 0;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &magnitude, &desiredSpeed, &flags, &sourceId) &&
        commandSetGroundedWalk(actor, magnitude, desiredSpeed, flags, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_ClearGroundedWalkDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &sourceId) &&
        commandClearGroundedWalk(actor, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_SetGroundedSpeedDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    float magnitude = 0.0f;
    float walkDesiredSpeed = 0.0f;
    float runDesiredSpeed = 0.0f;
    obse::UInt32 flags = 0;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &magnitude, &walkDesiredSpeed, &runDesiredSpeed, &flags, &sourceId) &&
        commandSetGroundedSpeed(actor, magnitude, walkDesiredSpeed, runDesiredSpeed, flags, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_SetGroundedSpeedScaleDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    float magnitude = 0.0f;
    float walkScale = 1.0f;
    float runScale = 1.0f;
    obse::UInt32 flags = 0;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &magnitude, &walkScale, &runScale, &flags, &sourceId) &&
        commandSetGroundedSpeedScale(actor, magnitude, walkScale, runScale, flags, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_SetJumpDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    float magnitude = 0.0f;
    float jumpHeightScale = 1.0f;
    float jumpImpulseCap = 0.0f;
    obse::UInt32 flags = 0;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &magnitude, &jumpHeightScale, &jumpImpulseCap, &flags, &sourceId) &&
        commandSetJump(actor, magnitude, jumpHeightScale, jumpImpulseCap, flags, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_ClearJumpDiscipline_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    obse::UInt32 sourceId = 0;
    if (extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor, &sourceId) &&
        commandClearJump(actor, sourceId)) {
        setSuccess(result);
    }
    return true;
}

bool __cdecl Cmd_GetGroundedMovementMode_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (result && extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        *result = static_cast<double>(tes::actorGroundMovementMode(reinterpret_cast<tes::Actor*>(actor)));
    }
    return true;
}

bool __cdecl Cmd_GetGroundedDesiredSpeed_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = horizontalLength(proxy.desiredX(), proxy.desiredY());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedVanillaSpeed_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (result && extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        *result = tes::actorVanillaMovementSpeed(reinterpret_cast<tes::Actor*>(actor));
    }
    return true;
}

bool __cdecl Cmd_GetGroundedVelocitySpeed_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = horizontalLength(proxy.velocityX(), proxy.velocityY());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportStatus_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportStatus());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedActiveState_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.activeStateId());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedPendingState_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.pendingStateId());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedEffectiveState_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.effectiveStateId());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportSlope_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportSlopeAngle());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportEndpoint0_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportEndpointHeight0());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportEndpoint1_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportEndpointHeight1());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedControllerFlags_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.flags());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportGate_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportGate());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedVerticalVelocity_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.velocityZ());
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportNormalX_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportNormal().x);
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportNormalY_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportNormal().y);
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportNormalZ_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportNormal().z);
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportVectorX_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportVector().x);
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportVectorY_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportVector().y);
    }
    return true;
}

bool __cdecl Cmd_GetGroundedSupportVectorZ_Execute(
    obse::ParamInfo* paramInfo,
    void* scriptData,
    obse::TESObjectREFR* thisObj,
    obse::TESObjectREFR* containingObj,
    obse::Script* scriptObj,
    obse::ScriptEventList* eventList,
    double* result,
    obse::UInt32* opcodeOffsetPtr)
{
    clearResult(result);
    void* actor = nullptr;
    if (!extractArgs(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, eventList, &actor)) {
        return true;
    }

    auto proxy = proxyViewForActor(actor);
    if (result && proxy.valid()) {
        *result = static_cast<double>(proxy.supportVector().z);
    }
    return true;
}

obse::CommandInfo kCommands[] = {
    {"SetSlowfallDiscipline", "", 0, "Set active Slowfall movement discipline state", 0, 5, kParams_SetSlowfall, Cmd_SetSlowfallDiscipline_Execute, nullptr, nullptr, 0},
    {"ClearSlowfallDiscipline", "", 0, "Clear Slowfall movement discipline state by source", 0, 2, kParams_ClearBySource, Cmd_ClearSlowfallDiscipline_Execute, nullptr, nullptr, 0},
    {"SetClimbingDiscipline", "", 0, "Set active Climbing movement discipline state", 0, 5, kParams_SetClimbing, Cmd_SetClimbingDiscipline_Execute, nullptr, nullptr, 0},
    {"ClearClimbingDiscipline", "", 0, "Clear Climbing movement discipline state by source", 0, 2, kParams_ClearBySource, Cmd_ClearClimbingDiscipline_Execute, nullptr, nullptr, 0},
    {"SetGroundedWalkDiscipline", "", 0, "Set active grounded walking desired speed cap", 0, 5, kParams_SetGroundedWalk, Cmd_SetGroundedWalkDiscipline_Execute, nullptr, nullptr, 0},
    {"ClearGroundedWalkDiscipline", "", 0, "Clear grounded walking state by source", 0, 2, kParams_ClearBySource, Cmd_ClearGroundedWalkDiscipline_Execute, nullptr, nullptr, 0},
    {"SetGroundedSpeedDiscipline", "", 0, "Set active grounded walk/run desired speed caps", 0, 6, kParams_SetGroundedSpeed, Cmd_SetGroundedSpeedDiscipline_Execute, nullptr, nullptr, 0},
    {"SetGroundedSpeedScaleDiscipline", "", 0, "Set active grounded walk/run speed correction scales", 0, 6, kParams_SetGroundedSpeedScale, Cmd_SetGroundedSpeedScaleDiscipline_Execute, nullptr, nullptr, 0},
    {"SetJumpDiscipline", "", 0, "Set active jump height correction scale or impulse cap", 0, 6, kParams_SetJump, Cmd_SetJumpDiscipline_Execute, nullptr, nullptr, 0},
    {"ClearJumpDiscipline", "", 0, "Clear jump correction state by source", 0, 2, kParams_ClearBySource, Cmd_ClearJumpDiscipline_Execute, nullptr, nullptr, 0},
    {"GetGroundedMovementMode", "", 0, "Get decoded grounded movement mode: 0 none, 1 walk, 2 run", 0, 1, kParams_ActorOnly, Cmd_GetGroundedMovementMode_Execute, nullptr, nullptr, 0},
    {"GetGroundedDesiredSpeed", "", 0, "Get controller desired horizontal speed from proxy +0x290", 0, 1, kParams_ActorOnly, Cmd_GetGroundedDesiredSpeed_Execute, nullptr, nullptr, 0},
    {"GetGroundedVelocitySpeed", "", 0, "Get solved horizontal velocity from proxy +0x2E0", 0, 1, kParams_ActorOnly, Cmd_GetGroundedVelocitySpeed_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportStatus", "", 0, "Get support status from proxy +0x260", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportStatus_Execute, nullptr, nullptr, 0},
    {"GetGroundedActiveState", "", 0, "Get active hk character state from proxy +0x1EC", 0, 1, kParams_ActorOnly, Cmd_GetGroundedActiveState_Execute, nullptr, nullptr, 0},
    {"GetGroundedPendingState", "", 0, "Get pending character state from proxy +0x2A0", 0, 1, kParams_ActorOnly, Cmd_GetGroundedPendingState_Execute, nullptr, nullptr, 0},
    {"GetGroundedEffectiveState", "", 0, "Get effective character state, pending unless sentinel then active", 0, 1, kParams_ActorOnly, Cmd_GetGroundedEffectiveState_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportSlope", "", 0, "Get smoothed support slope angle from proxy +0x32C", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportSlope_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportEndpoint0", "", 0, "Get cached support endpoint 0 height from proxy +0x240", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportEndpoint0_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportEndpoint1", "", 0, "Get cached support endpoint 1 height from proxy +0x244", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportEndpoint1_Execute, nullptr, nullptr, 0},
    {"GetGroundedControllerFlags", "", 0, "Get controller flags from proxy +0x1F4", 0, 1, kParams_ActorOnly, Cmd_GetGroundedControllerFlags_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportGate", "", 0, "Get support acceptance gate byte from proxy +0x250", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportGate_Execute, nullptr, nullptr, 0},
    {"GetGroundedVerticalVelocity", "", 0, "Get vertical velocity from proxy +0x2E8", 0, 1, kParams_ActorOnly, Cmd_GetGroundedVerticalVelocity_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportNormalX", "", 0, "Get support normal X from proxy +0x270", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportNormalX_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportNormalY", "", 0, "Get support normal Y from proxy +0x274", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportNormalY_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportNormalZ", "", 0, "Get support normal Z from proxy +0x278", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportNormalZ_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportVectorX", "", 0, "Get support output vector X from proxy +0x280", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportVectorX_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportVectorY", "", 0, "Get support output vector Y from proxy +0x284", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportVectorY_Execute, nullptr, nullptr, 0},
    {"GetGroundedSupportVectorZ", "", 0, "Get support output vector Z from proxy +0x288", 0, 1, kParams_ActorOnly, Cmd_GetGroundedSupportVectorZ_Execute, nullptr, nullptr, 0},
    {"GetGroundedVanillaSpeed", "", 0, "Get selected vanilla movement speed from sub_5E65B0", 0, 1, kParams_ActorOnly, Cmd_GetGroundedVanillaSpeed_Execute, nullptr, nullptr, 0},
};

} // namespace

bool commandSetSlowfall(void* actor, float magnitude, float terminalSpeed, unsigned flags, unsigned sourceId)
{
    logCommandCall("SetSlowfallDiscipline", actor, sourceId);
    SlowfallSource source;
    source.sourceId = sourceId;
    source.magnitude = magnitude;
    source.terminalSpeed = terminalSpeed;
    source.flags = flags;
    registry().setSlowfall(reinterpret_cast<std::uintptr_t>(actor), source);
    return true;
}

bool commandClearSlowfall(void* actor, unsigned sourceId)
{
    logCommandCall("ClearSlowfallDiscipline", actor, sourceId);
    registry().clearSlowfall(reinterpret_cast<std::uintptr_t>(actor), sourceId);
    return true;
}

bool commandSetClimbing(void* actor, float magnitude, float climbSpeed, unsigned flags, unsigned sourceId)
{
    logCommandCall("SetClimbingDiscipline", actor, sourceId);
    ClimbingSource source;
    source.sourceId = sourceId;
    source.magnitude = magnitude;
    source.climbSpeed = climbSpeed;
    source.flags = flags;
    registry().setClimbing(reinterpret_cast<std::uintptr_t>(actor), source);
    return true;
}

bool commandClearClimbing(void* actor, unsigned sourceId)
{
    logCommandCall("ClearClimbingDiscipline", actor, sourceId);
    registry().clearClimbing(reinterpret_cast<std::uintptr_t>(actor), sourceId);
    return true;
}

bool commandSetGroundedWalk(
    void* actor,
    float magnitude,
    float desiredSpeed,
    unsigned flags,
    unsigned sourceId)
{
    logCommandCall("SetGroundedWalkDiscipline", actor, sourceId);
    GroundedWalkSource source;
    source.sourceId = sourceId;
    source.magnitude = magnitude;
    source.walkDesiredSpeed = desiredSpeed;
    source.flags = flags;
    registry().setGroundedWalk(reinterpret_cast<std::uintptr_t>(actor), source);
    return true;
}

bool commandSetGroundedSpeed(
    void* actor,
    float magnitude,
    float walkDesiredSpeed,
    float runDesiredSpeed,
    unsigned flags,
    unsigned sourceId)
{
    logCommandCall("SetGroundedSpeedDiscipline", actor, sourceId);
    GroundedWalkSource source;
    source.sourceId = sourceId;
    source.magnitude = magnitude;
    source.walkDesiredSpeed = walkDesiredSpeed;
    source.runDesiredSpeed = runDesiredSpeed;
    source.flags = flags;
    registry().setGroundedWalk(reinterpret_cast<std::uintptr_t>(actor), source);
    return true;
}

bool commandSetGroundedSpeedScale(
    void* actor,
    float magnitude,
    float walkScale,
    float runScale,
    unsigned flags,
    unsigned sourceId)
{
    logCommandCall("SetGroundedSpeedScaleDiscipline", actor, sourceId);
    GroundedWalkSource source;
    source.sourceId = sourceId;
    source.magnitude = magnitude;
    source.walkScale = walkScale;
    source.runScale = runScale;
    source.flags = flags;
    registry().setGroundedWalk(reinterpret_cast<std::uintptr_t>(actor), source);
    return true;
}

bool commandClearGroundedWalk(void* actor, unsigned sourceId)
{
    logCommandCall("ClearGroundedWalkDiscipline", actor, sourceId);
    registry().clearGroundedWalk(reinterpret_cast<std::uintptr_t>(actor), sourceId);
    return true;
}

bool commandSetJump(
    void* actor,
    float magnitude,
    float jumpHeightScale,
    float jumpImpulseCap,
    unsigned flags,
    unsigned sourceId)
{
    logCommandCall("SetJumpDiscipline", actor, sourceId);
    JumpSource source;
    source.sourceId = sourceId;
    source.magnitude = magnitude;
    source.jumpHeightScale = jumpHeightScale;
    source.jumpImpulseCap = jumpImpulseCap;
    source.flags = flags;
    registry().setJump(reinterpret_cast<std::uintptr_t>(actor), source);
    return true;
}

bool commandClearJump(void* actor, unsigned sourceId)
{
    logCommandCall("ClearJumpDiscipline", actor, sourceId);
    registry().clearJump(reinterpret_cast<std::uintptr_t>(actor), sourceId);
    return true;
}

bool registerObseCommands(const obse::OBSEInterface* obse)
{
    if (!obse || !obse->SetOpcodeBase || !obse->RegisterCommand) {
        return false;
    }

    obse->SetOpcodeBase(kDaggersOpcodeBase);
    for (auto& command : kCommands) {
        if (!obse->RegisterCommand(&command)) {
            if (runtimeConfig().debugLogCommandRegistration) {
                char message[160] = {};
                std::snprintf(message, sizeof(message), "failed registering OBSE command %s", command.longName);
                runtimeLog(message);
            }
            return false;
        }
    }

    if (runtimeConfig().debugLogCommandRegistration) {
        constexpr unsigned commandCount = sizeof(kCommands) / sizeof(kCommands[0]);
        char message[192] = {};
        std::snprintf(
            message,
            sizeof(message),
            "registered %u OBSE commands opcodeBase=0x%04X lastOpcode=0x%04X",
            commandCount,
            static_cast<unsigned>(kDaggersOpcodeBase),
            static_cast<unsigned>(kDaggersOpcodeBase + commandCount - 1));
        runtimeLog(message);
    }

    return true;
}

} // namespace legstuff
