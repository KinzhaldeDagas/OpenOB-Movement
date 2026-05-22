// 0x473600 @ 0x473600
void __thiscall sub_473600(int this, int a2)
{
  bool v3; // zf
  TESSaveLoad *v5; // ecx
  UInt32 v6; // eax
  TESSaveLoad *v7; // ecx
  TESSaveLoad *v8; // ecx
  char v9; // bl
  _WORD *v10; // esi
  char v11; // cl
  _WORD *v12; // edi
  int v13; // edx
  TESSaveLoad *v14; // ecx
  _DWORD *v15; // edi
  _DWORD *v16; // edi
  _DWORD *v17; // ecx
  char v18; // al
  float **v19; // ebx
  const char *v20; // eax
  int v21; // esi
  int v22; // edi
  float **v23; // eax
  int (__thiscall *v24)(int); // edx
  int v25; // eax
  int v26; // eax
  int v27; // eax
  int v28; // esi
  int v29; // eax
  char v30; // al
  int v31; // eax
  float *v32; // esi
  TESSaveLoad *v33; // ecx
  int v34; // eax
  TESSaveLoad *v35; // ecx
  UInt32 *v36; // edi
  UInt32 v37; // esi
  TESForm *v38; // eax
  const char *v39; // eax
  _WORD *v40; // edi
  unsigned int v41; // esi
  int v42; // [esp-4h] [ebp-40h]
  int v43; // [esp+0h] [ebp-3Ch]
  int v44; // [esp+0h] [ebp-3Ch]
  int v45; // [esp+4h] [ebp-38h]
  int v46; // [esp+4h] [ebp-38h]
  int v47; // [esp+4h] [ebp-38h]
  size_t v48; // [esp+8h] [ebp-34h]
  size_t v49; // [esp+8h] [ebp-34h]
  size_t v50; // [esp+8h] [ebp-34h]
  size_t v51; // [esp+8h] [ebp-34h]
  size_t v52; // [esp+8h] [ebp-34h]
  size_t v53; // [esp+8h] [ebp-34h]
  size_t v54; // [esp+8h] [ebp-34h]
  size_t v55; // [esp+8h] [ebp-34h]
  size_t v56; // [esp+8h] [ebp-34h]
  size_t v57; // [esp+8h] [ebp-34h]
  size_t v58; // [esp+8h] [ebp-34h]
  size_t v59; // [esp+8h] [ebp-34h]
  size_t v60; // [esp+8h] [ebp-34h]
  int v61; // [esp+8h] [ebp-34h]
  float v62; // [esp+8h] [ebp-34h]
  size_t v63; // [esp+8h] [ebp-34h]
  const char *v64; // [esp+8h] [ebp-34h]
  char v65; // [esp+1Dh] [ebp-1Fh] BYREF
  char v66; // [esp+1Eh] [ebp-1Eh] BYREF
  char v67; // [esp+1Fh] [ebp-1Dh] BYREF
  float **v68; // [esp+20h] [ebp-1Ch]
  int v69; // [esp+24h] [ebp-18h]
  UInt32 v70; // [esp+28h] [ebp-14h]
  int Src; // [esp+2Ch] [ebp-10h] BYREF
  UInt32 v72; // [esp+30h] [ebp-Ch]
  int v73; // [esp+34h] [ebp-8h] BYREF
  int v74; // [esp+38h] [ebp-4h] BYREF

  v3 = Global_DebugSaveBuffer == 0; /*0x473608*/
  v5 = SaveLoad_CurrentSavegame; /*0x473611*/
  v73 = 0; /*0x473617*/
  v6 = v5->unk000[5]; /*0x47361b*/
  v72 = 0; /*0x47361f*/
  v70 = v6; /*0x473623*/
  if ( !v3 ) /*0x473627*/
    v70 = v6; /*0x473629*/
  if ( sub_45A170() ) /*0x47362d*/
  {
    v7 = SaveLoad_CurrentSavegame; /*0x473636*/
    LODWORD(v48) = 4; /*0x47363c*/
    Src = 0x4B4F4C42; /*0x473643*/
    SaveLoad_SaveData((int)v7, &Src, v48); /*0x47364b*/
    v8 = SaveLoad_CurrentSavegame; /*0x473650*/
    LODWORD(v49) = 2; /*0x473659*/
    v72 = SaveLoad_CurrentSavegame->unk000[5]; /*0x473660*/
    SaveLoad_SaveData((int)v8, &v73, v49); /*0x473664*/
  }
  LODWORD(v48) = 4; /*0x473669*/
  SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, (void *)(this + 0xBC), v48);// ActorAnimData save writes +0xBC playback/root-motion multiplier as persisted 4-byte value. /*0x473678*/
  LODWORD(v50) = 4;                             // ActorAnimData save writes +0xC0 secondary playback/root-motion multiplier as persisted 4-byte value. /*0x473683*/
  SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, (void *)(this + 0xC0), v50); /*0x47368c*/
  LODWORD(v51) = 0xC; /*0x473697*/
  SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, (void *)(this + 0xC), v51); /*0x47369d*/
  LODWORD(v52) = 4; /*0x4736a2*/
  SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, (void *)(this + 0x38), v52); /*0x4736ae*/
  LODWORD(v53) = 1; /*0x4736b9*/
  SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, (void *)(this + 0x90), v53); /*0x4736c2*/
  v9 = 0; /*0x4736c7*/
  v10 = (_WORD *)(this + 0x3C); /*0x4736c9*/
  v67 = 0; /*0x4736cc*/
  v11 = 0; /*0x4736d0*/
  v12 = (_WORD *)(this + 0x3C); /*0x4736d2*/
  v13 = 5; /*0x4736d4*/
  do /*0x4736fe*/
  {
    if ( *v12 != 0xFF && *v12 != 0xFFFF ) /*0x4736ed*/
      v9 |= 1 << v11; /*0x4736f3*/
    ++v11; /*0x4736f5*/
    ++v12; /*0x4736f8*/
    --v13; /*0x4736fb*/
  }
  while ( v13 ); /*0x4736fe*/
  LODWORD(v54) = 1; /*0x473700*/
  v14 = SaveLoad_CurrentSavegame; /*0x473707*/
  v67 = v9; /*0x47370d*/
  SaveLoad_SaveData((int)v14, &v67, v54); /*0x473711*/
  v15 = (_DWORD *)(this + 0xA0); /*0x473716*/
  v69 = 0; /*0x47371c*/
  v68 = (float **)(this + 0xA0); /*0x473724*/
  Src = 5; /*0x473728*/
  do /*0x473844*/
  {
    if ( *v10 != 0xFF && *v10 != 0xFFFF ) /*0x473741*/
    {
      LODWORD(v55) = 2; /*0x47374d*/
      SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, v10, v55); /*0x473750*/
      LODWORD(v56) = 4; /*0x47375b*/
      v16 = v15 + 0xFFFFFFEA; /*0x47375d*/
      SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, v16, v56); /*0x473761*/
      LODWORD(v57) = 4; /*0x47376f*/
      SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, v16 + 5, v57); /*0x473775*/
      LODWORD(v58) = 2; /*0x473780*/
      SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, v10 + 0x1A, v58); /*0x473786*/
      LODWORD(v59) = 4; /*0x473791*/
      SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, v16 + 0xD, v59); /*0x473794*/
      v17 = *(_DWORD **)(this + 0x9C); /*0x4737a1*/
      v45 = (unsigned __int16)*v10; /*0x4737a7*/
      v66 = 0xFF; /*0x4737a8*/
      v18 = sub_470960(v17, v45, &v74); /*0x4737ad*/
      v19 = v68; /*0x4737b4*/
      if ( v18 ) /*0x4737b8*/
        v66 = (*(int (__thiscall **)(int, float *))(*(_DWORD *)v74 + 0x14))(v74, *v68); /*0x4737c8*/
      if ( !*v19 ) /*0x4737cc*/
      {
        v20 = (const char *)(*(int (__thiscall **)(int, _DWORD, int, _DWORD, _DWORD))(*(_DWORD *)a2 + 0xD4))( /*0x4737ed*/
                              a2,
                              *(_DWORD *)(a2 + 0xC),
                              v69,
                              (unsigned __int16)*v10,
                              *v16);
        PrintError( /*0x4737f5*/
          "%s %08X has a sequence in slot %i with group %i and action %i, but the sequence is NULL.",
          v20,
          v42,
          v43,
          v46,
          v61);
        v66 = 0xFE; /*0x4737fd*/
      }
      LODWORD(v60) = 1; /*0x473808*/
      SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, &v66, v60); /*0x47380f*/
      if ( *v19 ) /*0x473814*/
        BSAnimGroupSequence_SaveState(*v19, *(float *)(this + 0x94)); /*0x473824*/
    }
    ++v69; /*0x473832*/
    v15 = v68 + 1; /*0x473836*/
    ++v10; /*0x473839*/
    v3 = Src-- == 1; /*0x47383c*/
    ++v68; /*0x473840*/
  }
  while ( !v3 ); /*0x473844*/
  v21 = a2; /*0x47384a*/
  v22 = 0; /*0x47384e*/
  if ( *(float *)&a2 != 0.0 ) /*0x473852*/
  {
    if ( (*(unsigned __int8 (__thiscall **)(int))(*(_DWORD *)a2 + 0x190))(a2) ) /*0x47385e*/
      v22 = v21; /*0x473864*/
  }
  v23 = *(float ***)(this + 0xD0); /*0x473866*/
  v62 = *(float *)(this + 0x94); /*0x473875*/
  if ( v23 ) /*0x473879*/
    sub_472D10(v22, v23, (_DWORD *)this, v62); /*0x47387c*/
  else
    sub_472D10(v22, *(float ***)(this + 0xCC), (_DWORD *)this, v62); /*0x473886*/
  LODWORD(v55) = 1; /*0x473894*/
  SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, (void *)(this + 0xC4), v55); /*0x47389c*/
  v24 = *(int (__thiscall **)(int))(*(_DWORD *)(v22 + 0x5C) + 0x30); /*0x4738a4*/
  v65 = 0; /*0x4738aa*/
  if ( v24(v22 + 0x5C) )
  {
    v25 = (*(int (__thiscall **)(_DWORD, const char *))(**(_DWORD **)(*(_DWORD *)(this + 0x98) + 0x7C) + 0x4C))( /*0x4738ce*/
            *(_DWORD *)(*(_DWORD *)(this + 0x98) + 0x7C),
            "magicNode");
    if ( v25 )
    {
      v26 = (*(int (__thiscall **)(int))(*(_DWORD *)v25 + 8))(v25); /*0x4738df*/
      if ( v26 )
      {
        if ( *(_WORD *)(v26 + 0xB6) )
        {
          v27 = **(_DWORD **)(v26 + 0xB0); /*0x4738fd*/
          if ( v27 )
          {
            v28 = *(_DWORD *)(v27 + 0xC); /*0x473907*/
            if ( v28 )
            {
              v29 = (*(int (__thiscall **)(int))(*(_DWORD *)v28 + 4))(v28); /*0x473919*/
              if ( v29 ) /*0x47391d*/
              {
                while ( (BSStringT *)v29 != &stru_B3CAC0 ) /*0x473925*/
                {
                  v29 = *(_DWORD *)(v29 + 4); /*0x47392b*/
                  if ( !v29 ) /*0x473930*/
                    goto LABEL_35; /*0x473930*/
                }
                v30 = 1; /*0x473a24*/
              }
              else
              {
LABEL_35:
                v30 = 0; /*0x473932*/
              }
              v31 = v30 != 0 ? v28 : 0;
              if ( v31 ) /*0x47393a*/
              {
                if ( NiTMap_GetAt((_DWORD *)(v31 + 0x58), (int)"SpecialIdle_Cast", &a2) ) /*0x473949*/
                {
                  v32 = (float *)a2; /*0x473952*/
                  if ( *(float *)&a2 != 0.0 ) /*0x473958*/
                  {
                    v33 = SaveLoad_CurrentSavegame; /*0x47395a*/
                    v65 = 1; /*0x473960*/
                    if ( LOBYTE(v33[1].createdObjectList.next) >= 0x40u ) /*0x473968*/
                    {
                      LODWORD(v63) = 1; /*0x47396a*/
                      SaveLoad_SaveData((int)v33, &v65, v63); /*0x473971*/
                    }
                    BSAnimGroupSequence_SaveState(v32, *(float *)(this + 0x94)); /*0x473982*/
                    v34 = *(_DWORD *)(v22 + 0x60); /*0x473989*/
                    *(float *)&a2 = 0.0; /*0x47398c*/
                    if ( v34 ) /*0x473992*/
                      a2 = *(int *)(v34 + 0x10); /*0x473997*/
                    LODWORD(v63) = 4; /*0x4739a1*/
                    SaveLoad_SaveData((int)SaveLoad_CurrentSavegame, &a2, v63); /*0x4739a8*/
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  v35 = SaveLoad_CurrentSavegame; /*0x4739ad*/
  if ( LOBYTE(SaveLoad_CurrentSavegame[1].createdObjectList.next) >= 0x40u && !v65 ) /*0x4739bd*/
  {
    LODWORD(v63) = 1; /*0x4739bf*/
    SaveLoad_SaveData((int)v35, &v65, v63); /*0x4739c6*/
    v35 = SaveLoad_CurrentSavegame; /*0x4739cb*/
  }
  if ( Global_DebugSaveBuffer )
  {
    v36 = (UInt32 *)v35[1].unk030[1]; /*0x4739da*/
    v37 = v35->unk000[5]; /*0x4739e2*/
    if ( v36 )
    {
      v38 = TESForm_LookupByFormID(*v36); /*0x4739ea*/
      v39 = (const char *)((int (__thiscall *)(TESForm *, _DWORD, int, const char *))v38->vtbl->GetEditorName)( /*0x473a0a*/
                            v38,
                            *(UInt32 *)((char *)v36 + 5),
                            0x1256,
                            "..\\TES Shared\\Animation.cpp");
      sub_40FEC0(
        "SaveGame(): %-5i for form %08X %s with flags %08X ending at line %i in file %s",
        v37 - v70,
        *v36,
        v39,
        v44,
        v47,
        v64);
    }
    else
    {
      sub_40FEC0("SaveGame(): %-5i ending at line %i in file %s", v37 - v70, 0x1256, "..\\TES Shared\\Animation.cpp");
    }
  }
  if ( sub_45A170() ) /*0x473a4d*/
  {
    v40 = (_WORD *)v72; /*0x473a5c*/
    v41 = SaveLoad_CurrentSavegame->unk000[5]; /*0x473a60*/
    if ( v41 > v72 + 0xFFFF ) /*0x473a6b*/
      PrintError( /*0x473a7c*/
        "Save Game Block in file %s on line %i is greater than maximum short size",
        "..\\TES Shared\\Animation.cpp",
        0x1256);
    *v40 = v41 - (_WORD)v40; /*0x473a86*/
  }
}
