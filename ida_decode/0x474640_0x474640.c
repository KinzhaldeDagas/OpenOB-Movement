// 0x474640 @ 0x474640
// Final name: ActorAnimData_PlaySequence. Selects slot, handles slot aliases 5/6, stops/morphs prior sequence, applies Blend: note fade, starts the new BSAnimGroupSequence.
int __thiscall sub_474530(_DWORD *this, int a2, float a3, int a4)
{
  int v7; // ecx
  int v8; // edi
  int v9; // ebx
  int v10; // ebp
  int v12; // eax
  int v13; // eax
  int v14; // ebx
  float v15; // ebx
  char v16; // bl
  int v17; // ebx
  unsigned __int8 v18; // al
  int v19; // edx
  NiNode *v20; // edi
  float v21; // [esp+8h] [ebp-38h]
  int v22; // [esp+28h] [ebp-18h]
  int v23; // [esp+2Ch] [ebp-14h]
  int v24; // [esp+30h] [ebp-10h]

  v7 = AnimKey_GetGroupID(LOBYTE(a3)); /*0x474563*/
  v24 = v7; /*0x47456f*/
  v22 = a4; /*0x474573*/
  if ( a4 == 0xFFFFFFFF ) /*0x474577*/
    v22 = *(_DWORD *)(0x24 * v7 + 0xB102E8); /*0x474583*/
  v23 = v22; /*0x47458b*/
  if ( v22 == 5 ) /*0x474592*/
  {
    v22 = 0; /*0x4745a3*/
  }
  else if ( v22 == 6 ) /*0x474597*/
  {
    v22 = 3; /*0x474599*/
  }
  v8 = *(this + v22 + 0x28); /*0x4745af*/
  v9 = 0; /*0x4745b6*/
  LOBYTE(a4) = 0; /*0x4745ba*/
  if ( v8 ) /*0x4745bf*/
    v9 = *(_DWORD *)(v8 + 0x44); /*0x4745c1*/
  v10 = a2; /*0x4745c4*/
  if ( !a2 || LOWORD(a3) == 0xFF ) /*0x4745d7*/
    return 0; /*0x474a86*/
  if ( *(_DWORD *)(a2 + 0x44) == 3 ) /*0x4745e1*/
    sub_6C9CB0(a2, 0.0, 0); /*0x4745ed*/
  if ( !*(_DWORD *)(v10 + 0x44)
    || *(_DWORD *)(v10 + 0x24)
    || InterfaceManager_IsMenuMode()
    && (NiNode *)*(this + 1) == PlayerCharacter_GetPlayerNode(TESDataHandler_g_PlayerRef, 0) )
  {
    if ( InterfaceManager_IsMenuMode() /*0x474655*/
      && (NiNode *)*(this + 1) == PlayerCharacter_GetPlayerNode(TESDataHandler_g_PlayerRef, 0)
      && !sub_45A500(SaveLoad_CurrentSavegame) )
    {
      ActorAnimData_ClearSlot(this, 4, 0.0); /*0x47466c*/
      ActorAnimData_ClearSlot(this, 0, 0.0); /*0x47467b*/
      ActorAnimData_ClearSlot(this, 1, 0.0); /*0x47468a*/
      ActorAnimData_ClearSlot(this, 2, 0.0); /*0x474699*/
      if ( *(this + 0x26) ) /*0x47469e*/
      {
        v12 = *(this + 0x2B); /*0x4746a8*/
        if ( v12 ) /*0x4746b0*/
        {
          if ( *(_DWORD *)(v12 + 0x44) ) /*0x4746b2*/
          {
            v13 = *(_DWORD *)(v12 + 0x58); /*0x4746b8*/
            if ( v13 ) /*0x4746bd*/
              sub_470B50(v13, 0.0); /*0x4746c6*/
            if ( *(_DWORD *)(*(this + 0x2B) + 0x44) == 5 ) /*0x4746d5*/
              sub_6C4480((_DWORD *)*(this + 0x26), 0.0); /*0x4746e3*/
            sub_6C9CB0(*(this + 0x2B), 0.0, 0); /*0x4746f6*/
          }
        }
      }
      *(this + 0x2B) = 0; /*0x4746fb*/
      *((_WORD *)this + 0x21) = 0xFF; /*0x47470a*/
      *((_WORD *)this + 0x3B) = 0xFF; /*0x47470e*/
      *(this + 0x15) = 0xFFFFFFFF; /*0x474714*/
      HighPRocess_DoAction_____(TESDataHandler_g_PlayerRef, 0xFFFFFFFF, 0); /*0x474723*/
      sub_4728C0((int)this); /*0x47472a*/
      v14 = v22; /*0x47472f*/
    }
    else if ( v9 == 1 ) /*0x47473c*/
    {
      v14 = v22; /*0x474754*/
      if ( v23 != v22 || *((_BYTE *)this + 0xC4) || *(_DWORD *)(v10 + 0x44) ) /*0x474765*/
        ActorAnimData_ClearSlot(this, v23, 0.0); /*0x474774*/
    }
    else
    {
      ActorAnimData_ClearSlot(this, v23, 0.0); /*0x474747*/
      v14 = v22; /*0x47474c*/
      v8 = 0; /*0x474750*/
    }
    *((_WORD *)this + v14 + 0x1E) = LOWORD(a3); /*0x47477e*/
    *(this + v14 + 0x28) = v10; /*0x474783*/
    if ( !InterfaceManager_IsMenuMode()
      || (NiNode *)*(this + 1) != PlayerCharacter_GetPlayerNode(TESDataHandler_g_PlayerRef, 0) )
    {
      if ( v8 )
      {
        sub_405070(&a2, *(_DWORD *)(v10 + 0x68)); /*0x4747b9*/
        sub_405070(&a3, *(_DWORD *)(v8 + 0x68)); /*0x4747ce*/
        v15 = a3; /*0x4747d3*/
        if ( TESAnimGroup_GetMorphKey((_BYTE *)LODWORD(a3)) )
        {
          v16 = TESAnimGroup_GetMorphKey((_BYTE *)LODWORD(v15)); /*0x4747f2*/
          if ( v16 == TESAnimGroup_GetMorphKey((_BYTE *)a2) )
          {
            v17 = *(_DWORD *)(v8 + 0xC); /*0x4747fd*/
            if ( v17 == *(_DWORD *)(v10 + 0xC) )
            {
              LOBYTE(a4) = 1; /*0x47480b*/
              if ( v10 == v8 )
              {
                PrintError(
                  "Morph Error: Trying to morph from sequence to itself.\r\n'%s' on '%s'.",
                  *(const char **)(v8 + 8),
                  *(const char **)(*(this + 1) + 8));
                LOBYTE(a4) = 0; /*0x47482a*/
              }
            }
            else
            {
              PrintError(
                "Morph Error: Controller count not the same.\r\n'%s' has %d controllers and\r\n'%s' has %d on '%s'.",
                *(const char **)(v8 + 8),
                v17,
                *(const char **)(v10 + 8),
                *(_DWORD *)(v10 + 0xC),
                *(const char **)(*(this + 1) + 8));
            }
          }
        }
        sub_7016A0((NiD3DVertexShader *)&a3); /*0x474838*/
        sub_7016A0((NiD3DVertexShader *)&a2); /*0x474849*/
        v14 = v22; /*0x47484e*/
      }
    }
    v18 = 0; /*0x474858*/
    a3 = flt_B06538; /*0x47485c*/
    if ( v8 ) /*0x474860*/
      v18 = *(_BYTE *)(*(_DWORD *)(v8 + 0x68) + 0x21); /*0x474865*/
    v19 = *(_DWORD *)(v10 + 0x68); /*0x474868*/
    if ( *(_BYTE *)(v19 + 0x21) > v18 ) /*0x474870*/
      v18 = *(_BYTE *)(v19 + 0x21); /*0x474872*/
    if ( v18 ) /*0x474876*/
    {
      LODWORD(a3) = v18; /*0x47487b*/
      a3 = (double)v18 / dbl_A3AA50; /*0x474889*/
    }
    if ( InterfaceManager_IsMenuMode() && (NiNode *)*(this + 1) == TESDataHandler_g_PlayerRef->inventoryPC /*0x4748ae*/
      || sub_5790E0(0x40C, 0) )
    {
      a3 = flt_B06540; /*0x4748c0*/
    }
    if ( *((_BYTE *)this + 0xC4) ) /*0x4748c4*/
      a3 = 0.0; /*0x4748cf*/
    a3 = a3 / flt_B06530; /*0x4748dd*/
    *(float *)(v10 + 0x48) = *(float *)(v10 + 0x2C) + dbl_A2FC68; /*0x4748ea*/
    if ( a3 >= (double)flt_A34BA0 ) /*0x474900*/
    {
      if ( (_BYTE)a4 ) /*0x474951*/
      {
        sub_6C4060(v8, v10, a3, 0, 1.0, 1.0); /*0x47496d*/
      }
      else if ( !v8 || !*(_DWORD *)(v8 + 0x44) || !sub_6C4000(v8, v10, a3, 0, 1, 1.0, 0) ) /*0x474999*/
      {
        if ( (NiNode *)*(this + 1) == PlayerCharacter_GetPlayerNode(TESDataHandler_g_PlayerRef, 1) /*0x4749e9*/
          || (v20 = (NiNode *)*(this + 1), v20 == PlayerCharacter_GetPlayerNode(TESDataHandler_g_PlayerRef, 0))
          || sub_47F7B0(v20, (int)g_worldScenegraph->camera) && !byte_B333B8 )
        {
          sub_6C5C70((_DWORD *)*(this + 0x26), v10, 0.0, a3, 0, 0); /*0x474a2f*/
        }
        else
        {
          sub_470B20((_DWORD *)v10, 0, 1, 1.0, 0.0, 0); /*0x474a0d*/
        }
      }
    }
    else
    {
      sub_6C9BA0((_DWORD *)v10, 0, 1, 1.0, 0.0, 0, 0); /*0x47491c*/
    }
    if ( *(_DWORD *)(0x24 * v24 + 0xB102EC) <= 7u ) /*0x474a45*/
      *(this + v14 + 0x12) = 0; /*0x474a55*/
    if ( *((_BYTE *)this + 0xC4) ) /*0x474a5d*/
    {
      v21 = *((float *)this + 0x25); /*0x474a73*/
      *((_BYTE *)this + 0xC4) = 0; /*0x474a76*/
      sub_471230((int)this, v21, 0, 1); /*0x474a7d*/
    }
    return v10; /*0x474a82*/
  }
  else
  {
    *(this + v22 + 0x12) = 0; /*0x47461d*/
    return v10; /*0x474625*/
  }
}
