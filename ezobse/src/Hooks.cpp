#include "Hooks.hpp"

#include "Addresses.hpp"
#include "MovementDisciplines.hpp"
#include "Trampoline.hpp"

extern "C" std::uintptr_t OpenOBMovement_PostStateFirstReturn = legstuff::addr::kPostStateFirstReturn;
extern "C" std::uintptr_t OpenOBMovement_PostStateIterReturn = legstuff::addr::kPostStateIterReturn;
extern "C" std::uintptr_t OpenOBMovement_PostStateIterFinalReturn = legstuff::addr::kPostStateIterFinalReturn;
extern "C" std::uintptr_t OpenOBMovement_DesiredVectorReturn = legstuff::addr::kDesiredVectorReturn;
extern "C" std::uintptr_t OpenOBMovement_MovementStateAllowsVerticalDesired = legstuff::addr::kMovementStateAllowsVerticalDesired;
extern "C" std::uintptr_t OpenOBMovement_MovementVectorExtractReturn = legstuff::addr::kMovementVectorExtractReturn;
extern "C" std::uintptr_t OpenOBMovement_MovementVectorExtractOriginal = legstuff::addr::kMovementVectorExtractOriginal;
extern "C" std::uintptr_t OpenOBMovement_FallImpactContinue = legstuff::addr::kFallImpactContinue;
extern "C" std::uintptr_t OpenOBMovement_FallImpactSkip = legstuff::addr::kFallImpactSkip;

// The naked hooks below manually pop their pushed arguments after each call.
// Keep these thunks cdecl so the stack is cleaned exactly once.
extern "C" void __cdecl OpenOBMovement_PostStateThunk(legstuff::tes::BhkCharacterController* proxy)
{
    legstuff::onPostStateUpdate(proxy);
}

extern "C" void __cdecl OpenOBMovement_PostStateFinalThunk(legstuff::tes::BhkCharacterController* proxy)
{
    legstuff::onPostStateFinalWriteback(proxy);
}

extern "C" void __cdecl OpenOBMovement_DesiredVectorThunk(legstuff::tes::BhkCharacterController* proxy)
{
    legstuff::onDesiredVectorReady(proxy);
}

extern "C" void __cdecl OpenOBMovement_BeginMovementVectorExtractThunk(
    legstuff::tes::ActorAnimData* animData,
    legstuff::tes::Actor* actor)
{
    legstuff::beginAnimationMovementExtraction(actor, animData);
}

extern "C" void __cdecl OpenOBMovement_EndMovementVectorExtractThunk(legstuff::tes::ActorAnimData* animData)
{
    legstuff::endAnimationMovementExtraction(animData);
}

extern "C" bool __cdecl OpenOBMovement_FallImpactGuardThunk(legstuff::tes::BhkCharacterController* proxy, legstuff::tes::Actor* actor)
{
    return legstuff::onFallImpactGuard(proxy, actor);
}

namespace legstuff {
namespace {

PatchSite g_postFirst;
PatchSite g_postIter;
PatchSite g_postIterFinal;
PatchSite g_desiredVector;
PatchSite g_movementVectorExtract;
PatchSite g_fallGuard;

extern "C" void __declspec(naked) PostStateFirstHook()
{
    __asm {
        pushfd
        pushad
        sub esp, 80h
        movdqu xmmword ptr [esp+00h], xmm0
        movdqu xmmword ptr [esp+10h], xmm1
        movdqu xmmword ptr [esp+20h], xmm2
        movdqu xmmword ptr [esp+30h], xmm3
        movdqu xmmword ptr [esp+40h], xmm4
        movdqu xmmword ptr [esp+50h], xmm5
        movdqu xmmword ptr [esp+60h], xmm6
        movdqu xmmword ptr [esp+70h], xmm7
        push esi
        call OpenOBMovement_PostStateThunk
        add esp, 4
        movdqu xmm0, xmmword ptr [esp+00h]
        movdqu xmm1, xmmword ptr [esp+10h]
        movdqu xmm2, xmmword ptr [esp+20h]
        movdqu xmm3, xmmword ptr [esp+30h]
        movdqu xmm4, xmmword ptr [esp+40h]
        movdqu xmm5, xmmword ptr [esp+50h]
        movdqu xmm6, xmmword ptr [esp+60h]
        movdqu xmm7, xmmword ptr [esp+70h]
        add esp, 80h
        popad
        popfd

        // Stolen instruction at 0x8967E5:
        mov ecx, [edi+1A4h]
        jmp dword ptr [OpenOBMovement_PostStateFirstReturn]
    }
}

extern "C" void __declspec(naked) PostStateIterHook()
{
    __asm {
        pushfd
        pushad
        sub esp, 80h
        movdqu xmmword ptr [esp+00h], xmm0
        movdqu xmmword ptr [esp+10h], xmm1
        movdqu xmmword ptr [esp+20h], xmm2
        movdqu xmmword ptr [esp+30h], xmm3
        movdqu xmmword ptr [esp+40h], xmm4
        movdqu xmmword ptr [esp+50h], xmm5
        movdqu xmmword ptr [esp+60h], xmm6
        movdqu xmmword ptr [esp+70h], xmm7
        push esi
        call OpenOBMovement_PostStateThunk
        add esp, 4
        movdqu xmm0, xmmword ptr [esp+00h]
        movdqu xmm1, xmmword ptr [esp+10h]
        movdqu xmm2, xmmword ptr [esp+20h]
        movdqu xmm3, xmmword ptr [esp+30h]
        movdqu xmm4, xmmword ptr [esp+40h]
        movdqu xmm5, xmmword ptr [esp+50h]
        movdqu xmm6, xmmword ptr [esp+60h]
        movdqu xmm7, xmmword ptr [esp+70h]
        add esp, 80h
        popad
        popfd

        // Stolen instruction at 0x896A68:
        mov ecx, [ebx+1A4h]
        jmp dword ptr [OpenOBMovement_PostStateIterReturn]
    }
}

extern "C" void __declspec(naked) PostStateIterFinalHook()
{
    __asm {
        pushfd
        pushad
        sub esp, 80h
        movdqu xmmword ptr [esp+00h], xmm0
        movdqu xmmword ptr [esp+10h], xmm1
        movdqu xmmword ptr [esp+20h], xmm2
        movdqu xmmword ptr [esp+30h], xmm3
        movdqu xmmword ptr [esp+40h], xmm4
        movdqu xmmword ptr [esp+50h], xmm5
        movdqu xmmword ptr [esp+60h], xmm6
        movdqu xmmword ptr [esp+70h], xmm7
        push esi
        call OpenOBMovement_PostStateFinalThunk
        add esp, 4
        movdqu xmm0, xmmword ptr [esp+00h]
        movdqu xmm1, xmmword ptr [esp+10h]
        movdqu xmm2, xmmword ptr [esp+20h]
        movdqu xmm3, xmmword ptr [esp+30h]
        movdqu xmm4, xmmword ptr [esp+40h]
        movdqu xmm5, xmmword ptr [esp+50h]
        movdqu xmm6, xmmword ptr [esp+60h]
        movdqu xmm7, xmmword ptr [esp+70h]
        add esp, 80h
        popad
        popfd

        // Stolen instruction at 0x896C0C:
        cmp dword ptr ds:[0BA7A5Ch], 0
        jmp dword ptr [OpenOBMovement_PostStateIterFinalReturn]
    }
}

extern "C" void __declspec(naked) DesiredVectorHook()
{
    __asm {
        pushfd
        pushad
        sub esp, 80h
        movdqu xmmword ptr [esp+00h], xmm0
        movdqu xmmword ptr [esp+10h], xmm1
        movdqu xmmword ptr [esp+20h], xmm2
        movdqu xmmword ptr [esp+30h], xmm3
        movdqu xmmword ptr [esp+40h], xmm4
        movdqu xmmword ptr [esp+50h], xmm5
        movdqu xmmword ptr [esp+60h], xmm6
        movdqu xmmword ptr [esp+70h], xmm7
        push esi
        call OpenOBMovement_DesiredVectorThunk
        add esp, 4
        movdqu xmm0, xmmword ptr [esp+00h]
        movdqu xmm1, xmmword ptr [esp+10h]
        movdqu xmm2, xmmword ptr [esp+20h]
        movdqu xmm3, xmmword ptr [esp+30h]
        movdqu xmm4, xmmword ptr [esp+40h]
        movdqu xmm5, xmmword ptr [esp+50h]
        movdqu xmm6, xmmword ptr [esp+60h]
        movdqu xmm7, xmmword ptr [esp+70h]
        add esp, 80h
        popad
        popfd

        // Stolen instruction at 0x89638D:
        mov ecx, esi
        call dword ptr [OpenOBMovement_MovementStateAllowsVerticalDesired]
        jmp dword ptr [OpenOBMovement_DesiredVectorReturn]
    }
}

extern "C" void __declspec(naked) MovementVectorExtractHook()
{
    __asm {
        // Replaces the 0x63C872 call to 0x4723A0. At this point ECX/EDI are
        // ActorAnimData*, ESI is Actor*, and the original four call arguments
        // are already on the stack.
        pushfd
        push eax
        push ecx
        push edx
        push esi
        push edi
        call OpenOBMovement_BeginMovementVectorExtractThunk
        add esp, 8
        pop edx
        pop ecx
        pop eax
        popfd

        mov ecx, edi
        push dword ptr [esp+0Ch]
        push dword ptr [esp+0Ch]
        push dword ptr [esp+0Ch]
        push dword ptr [esp+0Ch]
        call dword ptr [OpenOBMovement_MovementVectorExtractOriginal]

        push edi
        call OpenOBMovement_EndMovementVectorExtractThunk
        add esp, 4

        add esp, 10h
        jmp dword ptr [OpenOBMovement_MovementVectorExtractReturn]
    }
}

extern "C" void __declspec(naked) FallImpactGuardHook()
{
    __asm {
        pushad
        sub esp, 80h
        movdqu xmmword ptr [esp+00h], xmm0
        movdqu xmmword ptr [esp+10h], xmm1
        movdqu xmmword ptr [esp+20h], xmm2
        movdqu xmmword ptr [esp+30h], xmm3
        movdqu xmmword ptr [esp+40h], xmm4
        movdqu xmmword ptr [esp+50h], xmm5
        movdqu xmmword ptr [esp+60h], xmm6
        movdqu xmmword ptr [esp+70h], xmm7
        push esi        // actor
        push ecx        // proxy
        call OpenOBMovement_FallImpactGuardThunk
        add esp, 8
        movdqu xmm0, xmmword ptr [esp+00h]
        movdqu xmm1, xmmword ptr [esp+10h]
        movdqu xmm2, xmmword ptr [esp+20h]
        movdqu xmm3, xmmword ptr [esp+30h]
        movdqu xmm4, xmmword ptr [esp+40h]
        movdqu xmm5, xmmword ptr [esp+50h]
        movdqu xmm6, xmmword ptr [esp+60h]
        movdqu xmm7, xmmword ptr [esp+70h]
        add esp, 80h
        mov [esp+28h], eax
        popad

        test eax, eax
        jnz protectedFall

        // Stolen instruction at 0x5EFD4D:
        and dword ptr [ecx+1F4h], 0FFFFFF7Fh
        jmp dword ptr [OpenOBMovement_FallImpactContinue]

    protectedFall:
        and dword ptr [ecx+1F4h], 0FFFFFF7Fh
        mov dword ptr [ecx+320h], 0
        jmp dword ptr [OpenOBMovement_FallImpactSkip]
    }
}

} // namespace

bool installHooks()
{
    bool ok = true;
    ok = writeRelativeJump(g_movementVectorExtract, addr::kMovementVectorExtractHook, reinterpret_cast<void*>(&MovementVectorExtractHook), addr::kHookLenMovementVectorExtract) && ok;
    ok = writeRelativeJump(g_desiredVector, addr::kDesiredVectorHook, reinterpret_cast<void*>(&DesiredVectorHook), addr::kHookLenDesiredVector) && ok;
    ok = writeRelativeJump(g_postFirst, addr::kPostStateFirstHook, reinterpret_cast<void*>(&PostStateFirstHook), addr::kHookLenPostState) && ok;
    ok = writeRelativeJump(g_postIter, addr::kPostStateIterHook, reinterpret_cast<void*>(&PostStateIterHook), addr::kHookLenPostState) && ok;
    ok = writeRelativeJump(g_postIterFinal, addr::kPostStateIterFinalHook, reinterpret_cast<void*>(&PostStateIterFinalHook), addr::kHookLenPostIterFinal) && ok;
    ok = writeRelativeJump(g_fallGuard, addr::kFallImpactGuardHook, reinterpret_cast<void*>(&FallImpactGuardHook), addr::kHookLenFallGuard) && ok;
    return ok;
}

void removeHooks()
{
    restorePatch(g_fallGuard);
    restorePatch(g_postIterFinal);
    restorePatch(g_postIter);
    restorePatch(g_postFirst);
    restorePatch(g_desiredVector);
    restorePatch(g_movementVectorExtract);
}

} // namespace legstuff
