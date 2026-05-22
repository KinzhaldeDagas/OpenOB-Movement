#pragma once

#include <cstdint>

namespace legstuff::addr {

// Oblivion.exe addresses decoded from the authoritative IDA database.
constexpr std::uintptr_t kPostStateFirstHook = 0x8967E5;
constexpr std::uintptr_t kPostStateFirstReturn = 0x8967EB;
constexpr std::uintptr_t kPostStateIterHook = 0x896A68;
constexpr std::uintptr_t kPostStateIterReturn = 0x896A6E;
constexpr std::uintptr_t kPostStateIterFinalHook = 0x896C0C;
constexpr std::uintptr_t kPostStateIterFinalReturn = 0x896C13;
constexpr std::uintptr_t kDesiredVectorHook = 0x89638D;
constexpr std::uintptr_t kDesiredVectorReturn = 0x896392;
constexpr std::uintptr_t kMovementStateAllowsVerticalDesired = 0x8903D0;
constexpr std::uintptr_t kMovementVectorExtractHook = 0x63C872;
constexpr std::uintptr_t kMovementVectorExtractReturn = 0x63C877;
constexpr std::uintptr_t kMovementVectorExtractOriginal = 0x4723A0;

constexpr std::uintptr_t kFallImpactGuardHook = 0x5EFD4D;
constexpr std::uintptr_t kFallImpactContinue = 0x5EFD57;
constexpr std::uintptr_t kFallImpactSkip = 0x5EFF16;

constexpr std::uintptr_t kMobileObjectGetCharProxy = 0x65A2C0;
constexpr std::uintptr_t kWriteVelocityToCollisionObject = 0x8AC0B0;
constexpr std::uintptr_t kResolveHitObject = 0x8AFCE0;
constexpr std::uintptr_t kNiObjectToRef = 0x4DC270;
constexpr std::uintptr_t kPlayerGetAnimData = 0x65D750;
constexpr std::uintptr_t kPlayerRef = 0xB333C4;
constexpr std::uintptr_t kTESGlobal = 0xB333A0;
constexpr std::uintptr_t kBhkWorldMGlobal = 0xB35C24;
constexpr std::uintptr_t kRayCastDataInit = 0x4F5EA0;
constexpr std::uintptr_t kRayCastSetFrom = 0x4F8840;
constexpr std::uintptr_t kRayCastSetTo = 0x4F90C0;
constexpr std::uintptr_t kTESCastRay = 0x446A10;
constexpr std::uintptr_t kScriptExtractArgs = 0x4FAE80;
constexpr std::uintptr_t kGetParentCell = 0x6ECC80;
constexpr std::uintptr_t kCellIsInterior = 0x4C97F0;
constexpr std::uintptr_t kInteriorCellWorldFromExtraData = 0x424180;
constexpr std::uintptr_t kSetLayerInteraction = 0x8A7F20;
constexpr std::uintptr_t kActorVerticalExtent = 0x5E0660;
constexpr std::uintptr_t kActorCurrentEncumbrance = 0x5E3500;
constexpr std::uintptr_t kActorIsCreature = 0x5E3270;
constexpr std::uintptr_t kActorMovementSpeedSelector = 0x5E65B0;
constexpr std::uintptr_t kControllerRadius = 0x8913C0;
constexpr std::uintptr_t kHavokToWorldScale = 0xA372E0;

constexpr std::uintptr_t kHookLenPostState = 6;
constexpr std::uintptr_t kHookLenPostIterFinal = 7;
constexpr std::uintptr_t kHookLenFallGuard = 10;
constexpr std::uintptr_t kHookLenDesiredVector = 5;
constexpr std::uintptr_t kHookLenMovementVectorExtract = 5;

} // namespace legstuff::addr
