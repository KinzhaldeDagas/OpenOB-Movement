// 0x475590 @ 0x475590
void __userpurge sub_475590(
        AnimSequenceSingle *this@<ecx>,
        double st5_0@<st2>,
        double a3@<st1>,
        int a4@<ebp>,
        float a5)
{
  UInt32 *v7; // edi
  TESForm *v8; // eax
  const char *v9; // eax
  TESSaveLoad *v10; // ecx
  float v11; // edi
  char v12; // cl
  unsigned __int16 *v13; // ebp
  _DWORD *v14; // edi
  int v15; // eax
  bool v16; // zf
  double v17; // st7
  int v18; // ebx
  float *v19; // ecx
  unsigned __int16 v20; // ax
  float v21; // edi
  _DWORD *v22; // eax
  TESSaveLoad *v23; // ecx
  char v24; // bl
  int v25; // eax
  int v26; // eax
  int v27; // eax
  NiObject *v28; // eax
  NiObject *v29; // edi
  int v30; // ebp
  int v31; // edi
  unsigned __int16 v32; // ax
  TESSaveLoad *v33; // ecx
  UInt32 *v34; // edi
  UInt32 v35; // esi
  TESForm *v36; // eax
  UInt32 v37; // ebx
  UInt32 v38; // ecx
  const char *v39; // eax
  const char *v40; // eax
  UInt32 v41; // edx
  float v42; // [esp+8h] [ebp-34h]
  int v43; // [esp+Ch] [ebp-30h]
  size_t v44; // [esp+Ch] [ebp-30h]
  size_t v45; // [esp+Ch] [ebp-30h]
  size_t v46; // [esp+Ch] [ebp-30h]
  size_t v47; // [esp+Ch] [ebp-30h]
  size_t v48; // [esp+Ch] [ebp-30h]
  size_t v49; // [esp+Ch] [ebp-30h]
  size_t v50; // [esp+Ch] [ebp-30h]
  size_t v51; // [esp+Ch] [ebp-30h]
  size_t v52; // [esp+Ch] [ebp-30h]
  size_t v53; // [esp+Ch] [ebp-30h]
  size_t v54; // [esp+Ch] [ebp-30h]
  size_t v55; // [esp+Ch] [ebp-30h]
  size_t v56; // [esp+Ch] [ebp-30h]
  int v57; // [esp+Ch] [ebp-30h]
  int v58; // [esp+Ch] [ebp-30h]
  size_t v59; // [esp+10h] [ebp-2Ch]
  size_t v60; // [esp+10h] [ebp-2Ch]
  int v61; // [esp+10h] [ebp-2Ch]
  int v62; // [esp+10h] [ebp-2Ch]
  int v63; // [esp+10h] [ebp-2Ch]
  char v64; // [esp+22h] [ebp-1Ah] BYREF
  char v65; // [esp+23h] [ebp-19h] BYREF
  int v66; // [esp+24h] [ebp-18h] BYREF
  float v67; // [esp+28h] [ebp-14h]
  UInt32 v68; // [esp+2Ch] [ebp-10h]
  int v69; // [esp+30h] [ebp-Ch]
  int Dst; // [esp+34h] [ebp-8h] BYREF
  float v71; // [esp+38h] [ebp-4h] BYREF

  v66 = 0; /*0x4755a0*/
  v68 = 0; /*0x4755a4*/
  if ( sub_45A170() )
  {
    LODWORD(v59) = 4; /*0x4755bb*/
    SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, &Dst, v59); /*0x4755c2*/
    if ( Dst != 0x4B4F4C42 )
    {
      v7 = (UInt32 *)SaveLoad_CurrentSavegame[1].unk030[0]; /*0x4755d6*/
      if ( v7 )
      {
        v8 = TESForm_LookupByFormID(*v7); /*0x4755e3*/
        v9 = (const char *)((int (__thiscall *)(TESForm *, _DWORD, _DWORD))v8->vtbl->GetEditorName)( /*0x4755fe*/
                             v8,
                             *((unsigned __int8 *)v7 + 9),
                             *(UInt32 *)((char *)v7 + 5));
        PrintError(
          "LoadGame Buffer error: Block Header is incorrect in file %s on line %i.  Currently loading form is %08X %s wit"
          "h version %i and flags %08X",
          "..\\TES Shared\\Animation.cpp",
          0x125E,
          *v7,
          v9,
          v43,
          v61);
      }
      else
      {
        PrintError(
          "LoadGame Buffer error: Block Header is incorrect in file %s on line %i.  Current version is %i",
          "..\\TES Shared\\Animation.cpp",
          0x125E,
          LOBYTE(SaveLoad_CurrentSavegame[1].createdObjectList.next));
      }
    }
    v10 = SaveLoad_CurrentSavegame; /*0x475639*/
    LODWORD(v60) = 2; /*0x475642*/
    v68 = SaveLoad_CurrentSavegame->unk000[5]; /*0x475649*/
    SaveLoad_LoadData((int)v10, &v66, v60); /*0x47564d*/
  }
  v11 = a5; /*0x475652*/
  v67 = 0.0; /*0x475658*/
  if ( a5 != 0.0 ) /*0x47565c*/
  {
    if ( (*(unsigned __int8 (__thiscall **)(float))(*(_DWORD *)LODWORD(a5) + 0x190))(COERCE_FLOAT(LODWORD(a5))) ) /*0x475668*/
      v67 = v11; /*0x47566e*/
  }
  HIDWORD(v44) = a4; /*0x475678*/
  LODWORD(v44) = 4;                             // ActorAnimData load restores persisted +0xBC playback/root-motion multiplier. /*0x475679*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, (char *)this + 0xBC, v44); /*0x475682*/
  LODWORD(v45) = 4; /*0x475687*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, (char *)this + 0xC0, v45);// ActorAnimData load restores persisted +0xC0 secondary playback/root-motion multiplier. /*0x475696*/
  LODWORD(v46) = 0xC; /*0x4756a1*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, (char *)this + 0xC, v46); /*0x4756a7*/
  LODWORD(v47) = 4; /*0x4756b2*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, (char *)this + 0x38, v47); /*0x4756b8*/
  LODWORD(v48) = 1; /*0x4756bd*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, (char *)this + 0x90, v48); /*0x4756cc*/
  LODWORD(v49) = 1; /*0x4756d7*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, &v65, v49); /*0x4756de*/
  v12 = 0; /*0x4756e3*/
  a5 = 0.0; /*0x4756e5*/
  v13 = (unsigned __int16 *)((char *)this + 0x3C); /*0x4756e9*/
  v14 = (_DWORD *)((char *)this + 0x48); /*0x4756ec*/
  v69 = 5; /*0x4756ef*/
  do /*0x4757fa*/
  {
    if ( ((1 << v12) & v65) != 0 ) /*0x47570e*/
    {
      LODWORD(v50) = 2; /*0x47571a*/
      SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, v13, v50); /*0x47571d*/
      LODWORD(v51) = 4; /*0x475728*/
      SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, v14, v51); /*0x47572b*/
      LODWORD(v52) = 4; /*0x475739*/
      SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, v14 + 5, v52); /*0x47573f*/
      LODWORD(v53) = 2; /*0x47574a*/
      SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, v13 + 0x1A, v53); /*0x475750*/
      LODWORD(v54) = 4; /*0x47575b*/
      SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, v14 + 0xD, v54); /*0x47575e*/
      LODWORD(v55) = 1; /*0x475763*/
      SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, &v71, v55); /*0x475770*/
      v15 = LODWORD(v71); /*0x475775*/
      v16 = LOBYTE(v71) == 0xFE; /*0x475779*/
      v14[0x16] = 0; /*0x47577b*/
      if ( !v16 ) /*0x475782*/
      {
        v17 = *((float *)this + 0x25); /*0x475784*/
        v18 = LODWORD(a5); /*0x47578a*/
        *((_BYTE *)this + 0xC4) = 1; /*0x475790*/
        v42 = v17; /*0x475797*/
        ActorAnimData_RestorePlaySavedSlot((int)this, st5_0, a3, v17, v18, *v13, *v14, v42, v15); /*0x4757a5*/
        v19 = (float *)v14[0x16]; /*0x4757aa*/
        if ( v19 ) /*0x4757af*/
        {
          BSAnimGroupSequence_LoadState(v19, *((float *)this + 0x25)); /*0x4757bb*/
        }
        else
        {
          v20 = sub_49F550(); /*0x4757c2*/
          SaveLoad_AdvanceBufferOffset(SaveLoad_CurrentSavegame, v20); /*0x4757d1*/
          ActorAnimData_ClearSlot(this, v18, 0.0); /*0x4757df*/
        }
      }
    }
    v12 = LOBYTE(a5) + 1; /*0x4757e8*/
    ++v13; /*0x4757eb*/
    ++v14; /*0x4757ee*/
    v16 = v69-- == 1; /*0x4757f1*/
    ++LODWORD(a5); /*0x4757f6*/
  }
  while ( !v16 ); /*0x4757fa*/
  v21 = v67; /*0x475806*/
  *((_DWORD *)this + 0x33) = sub_475020(st5_0, a3, v67); /*0x475815*/
  if ( LOBYTE(SaveLoad_CurrentSavegame[1].createdObjectList.next) < 0x4Cu ) /*0x475828*/
    *((_DWORD *)this + 0x34) = sub_475020(st5_0, a3, v21); /*0x47583e*/
  v22 = *((_DWORD **)this + 0x33); /*0x475844*/
  if ( v22 ) /*0x47584c*/
  {
    if ( *v22 == 1 ) /*0x475851*/
      *((_DWORD *)this + 0x2C) = 0; /*0x475853*/
  }
  LODWORD(v50) = 1; /*0x475863*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, (char *)this + 0xC4, v50); /*0x47586c*/
  v23 = SaveLoad_CurrentSavegame; /*0x475871*/
  v64 = 1; /*0x475877*/
  if ( LOBYTE(v23[1].createdObjectList.next) < 0x40u || (LODWORD(v56) = 1, SaveLoad_LoadData((int)v23, &v64, v56), v64) ) /*0x475893*/
  {
    v24 = 0; /*0x4758a6*/
    if ( (*(int (__thiscall **)(int))(*(_DWORD *)(LODWORD(v67) + 0x5C) + 0x30))(LODWORD(v67) + 0x5C) ) /*0x4758a8*/
    {
      v25 = (*(int (__thiscall **)(_DWORD, const char *))(**(_DWORD **)(*((_DWORD *)this + 0x26) + 0x7C) + 0x4C))( /*0x4758c5*/
              *(_DWORD *)(*((_DWORD *)this + 0x26) + 0x7C),
              "magicNode");
      if ( v25 ) /*0x4758c9*/
      {
        v26 = (*(int (__thiscall **)(int))(*(_DWORD *)v25 + 8))(v25); /*0x4758d6*/
        if ( v26 ) /*0x4758da*/
        {
          if ( *(_WORD *)(v26 + 0xB6) ) /*0x4758e0*/
          {
            v27 = **(_DWORD **)(v26 + 0xB0); /*0x4758f4*/
            if ( v27 ) /*0x4758f8*/
            {
              v28 = NiRTTI_Cast(&stru_B3CAC0, *(NiObject **)(v27 + 0xC)); /*0x475907*/
              v29 = v28; /*0x47590c*/
              if ( v28 ) /*0x475913*/
              {
                if ( NiTMap_GetAt(&v28[0xB].__vftable, (int)"SpecialIdle_Cast", &a5) ) /*0x475926*/
                {
                  v30 = LODWORD(a5); /*0x475933*/
                  if ( a5 != 0.0 ) /*0x475939*/
                  {
                    sub_4715C0(v29, 0.0); /*0x475947*/
                    sub_470B20((_DWORD *)v30, 0, 0, 1.0, 0.0, 0); /*0x475963*/
                    LOWORD(v29[1].__vftable) |= 8u; /*0x475968*/
                    BSAnimGroupSequence_LoadState((float *)v30, *((float *)this + 0x25)); /*0x475979*/
                    LODWORD(v56) = 4; /*0x475984*/
                    SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, &v71, v56); /*0x47598b*/
                    v31 = *(_DWORD *)(LODWORD(v67) + 0x60); /*0x475994*/
                    if ( v31 ) /*0x475999*/
                    {
                      a5 = *(float *)(v30 + 0x30) * dbl_A31C70; /*0x4759a7*/
                      MagicCaster_CastingVFX_ClearSomething___(v31, 1, a5); /*0x4759b4*/
                      *(float *)(v31 + 0x10) = v71; /*0x4759bd*/
                    }
                    v24 = 1; /*0x4759c0*/
                  }
                }
              }
            }
          }
        }
      }
    }
    if ( LOBYTE(SaveLoad_CurrentSavegame[1].createdObjectList.next) >= 0x40u && !v24 ) /*0x4759d0*/
    {
      v32 = sub_49F550(); /*0x4759d2*/
      SaveLoad_AdvanceBufferOffset(SaveLoad_CurrentSavegame, v32 + 4); /*0x4759e4*/
    }
  }
  sub_471230((int)this, *((float *)this + 0x25), (_DWORD *)this + 6, 1); /*0x4759fb*/
  if ( sub_45A170() ) /*0x475a06*/
  {
    v33 = SaveLoad_CurrentSavegame; /*0x475a14*/
    v34 = (UInt32 *)SaveLoad_CurrentSavegame[1].unk030[0]; /*0x475a1a*/
    v35 = SaveLoad_CurrentSavegame->unk000[5]; /*0x475a22*/
    if ( v34 ) /*0x475a25*/
    {
      v36 = TESForm_LookupByFormID(*v34); /*0x475a2e*/
      v37 = v68; /*0x475a38*/
      v38 = v68 + (unsigned __int16)v66; /*0x475a3c*/
      if ( v35 <= v38 ) /*0x475a43*/
      {
        if ( v35 < v38 ) /*0x475a88*/
        {
          v40 = (const char *)((int (__thiscall *)(TESForm *, _DWORD, _DWORD))v36->vtbl->GetEditorName)( /*0x475aa1*/
                                v36,
                                *((unsigned __int8 *)v34 + 9),
                                *(UInt32 *)((char *)v34 + 5));
          PrintError( /*0x475ac0*/
            "LoadGame Buffer underrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version "
            "%i and flags %08X",
            v37 + (unsigned __int16)v66 - v35,
            "..\\TES Shared\\Animation.cpp",
            0x12DA,
            *v34,
            v40,
            v58,
            v63);
        }
      }
      else
      {
        v39 = (const char *)((int (__thiscall *)(TESForm *, _DWORD, _DWORD))v36->vtbl->GetEditorName)( /*0x475a58*/
                              v36,
                              *((unsigned __int8 *)v34 + 9),
                              *(UInt32 *)((char *)v34 + 5));
        PrintError( /*0x475a77*/
          "LoadGame Buffer overrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X",
          v35 - (unsigned __int16)v66 - v37,
          "..\\TES Shared\\Animation.cpp",
          0x12DA,
          *v34,
          v39,
          v57,
          v62);
      }
    }
    else
    {
      v41 = (unsigned __int16)v66 + v68; /*0x475ada*/
      if ( v35 <= v41 ) /*0x475adf*/
      {
        if ( v35 < v41 ) /*0x475b0b*/
          PrintError( /*0x475b26*/
            "LoadGame Buffer underrun of %i bytes in file %s on line %i.  Current version is %i",
            v68 + (unsigned __int16)v66 - v35,
            "..\\TES Shared\\Animation.cpp",
            0x12DA,
            LOBYTE(v33[1].createdObjectList.next));
      }
      else
      {
        PrintError( /*0x475afa*/
          "LoadGame Buffer overrun of %i bytes in file %s on line %i.  Current version is %i",
          v35 - (unsigned __int16)v66 - v68,
          "..\\TES Shared\\Animation.cpp",
          0x12DA,
          LOBYTE(v33[1].createdObjectList.next));
      }
    }
  }
}
