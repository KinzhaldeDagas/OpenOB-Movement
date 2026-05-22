// 0x474E90 @ 0x474E90
void __userpurge sub_474E90(
        Ni2DBuffer **Dst@<ecx>,
        double st5_0@<st2>,
        double st6_0@<st1>,
        double a4@<st0>,
        float a5,
        AnimSequenceSingle *a6)
{
  int v7; // eax
  AnimSequenceSingle *v8; // edi
  Ni2DBuffer *v9; // eax
  _DWORD *v10; // ebp
  int AnimationGroup; // eax
  int v12; // eax
  Ni2DBuffer *v13; // eax
  _DWORD *v14; // edi
  int v15; // eax
  float *v16; // esi
  unsigned __int16 v17; // ax
  int v18; // [esp-4h] [ebp-1Ch]
  int v19; // [esp+0h] [ebp-18h]
  size_t v20; // [esp+4h] [ebp-14h]
  size_t v21; // [esp+4h] [ebp-14h]
  size_t v22; // [esp+4h] [ebp-14h]
  size_t v23; // [esp+4h] [ebp-14h]
  size_t v24; // [esp+4h] [ebp-14h]
  float v25; // [esp+4h] [ebp-14h]
  char Dsta; // [esp+13h] [ebp-5h] BYREF
  int v27; // [esp+14h] [ebp-4h] BYREF

  LODWORD(v20) = 4; /*0x474e9d*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, Dst, v20); /*0x474ea0*/
  LODWORD(v21) = 4; /*0x474eab*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, Dst + 1, v21); /*0x474eb1*/
  LODWORD(v22) = 4; /*0x474ebc*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, Dst + 3, v22); /*0x474ec2*/
  LODWORD(v23) = 1; /*0x474ec7*/
  SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, &Dsta, v23); /*0x474ed4*/
  if ( Dsta ) /*0x474ede*/
  {
    LODWORD(v24) = 1; /*0x474eea*/
    SaveLoad_LoadData((int)SaveLoad_CurrentSavegame, &v27, v24); /*0x474ef1*/
    v7 = (int)Dst[2]; /*0x474ef6*/
    if ( !v7 ) /*0x474efb*/
      goto LABEL_13; /*0x474efb*/
    v8 = a6; /*0x474f02*/
    if ( !(unsigned __int8)ActorAnimData_InstallKFModel(a6, v7, 0) ) /*0x474f0b*/
      goto LABEL_13; /*0x474f12*/
    v9 = *Dst; /*0x474f18*/
    if ( *Dst == (Ni2DBuffer *)2 ) /*0x474f1d*/
    {
      v10 = *((_DWORD **)v8 + 0x27); /*0x474f26*/
      AnimationGroup = TESAnimGroup_GetAnimationGroup((TESAnimGroup *)Dst[2]->members.width); /*0x474f31*/
      if ( !sub_470960(v10, AnimationGroup, &a6) ) /*0x474f41*/
        goto LABEL_13; /*0x474f41*/
      *((_BYTE *)v8 + 0xC4) = 1; /*0x474f43*/
      v19 = (int)Dst[3]; /*0x474f52*/
      v18 = TESAnimGroup_GetAnimationGroup((TESAnimGroup *)Dst[2]->members.width); /*0x474f60*/
      v12 = (*(int (__thiscall **)(AnimSequenceSingle *, int))(*(_DWORD *)a6 + 0x10))(a6, v27); /*0x474f67*/
      v13 = (Ni2DBuffer *)ActorAnimData_PlaySequence(v8, v12, *(float *)&v18, v19); /*0x474f6c*/
    }
    else
    {
      if ( !v9 ) /*0x474f75*/
      {
        *Dst = (Ni2DBuffer *)1; /*0x474f77*/
        goto LABEL_13; /*0x474f7d*/
      }
      if ( v9 != (Ni2DBuffer *)3 ) /*0x474f82*/
        goto LABEL_13; /*0x474f82*/
      v14 = *((_DWORD **)v8 + 0x27); /*0x474f8a*/
      v15 = TESAnimGroup_GetAnimationGroup((TESAnimGroup *)Dst[2]->members.width); /*0x474f95*/
      if ( !sub_470960(v14, v15, &a6) ) /*0x474f9d*/
        goto LABEL_13; /*0x474fa4*/
      v13 = (Ni2DBuffer *)(*(int (__thiscall **)(AnimSequenceSingle *, int))(*(_DWORD *)a6 + 0x10))(a6, v27); /*0x474fb4*/
    }
    NiSmartPointer_Set__(Dst + 4, v13); /*0x474fba*/
LABEL_13:
    v16 = (float *)Dst[4]; /*0x474fc0*/
    if ( v16 ) /*0x474fc5*/
    {
      __asm { fld     [esp+10h+arg_0] } /*0x474fc7*/
      __asm { fstp    dword ptr [esp+14h+var_14]; float }
      BSAnimGroupSequence_LoadState(v16, v25); /*0x474fd1*/
    }
    else
    {
      v17 = sub_49F550(); /*0x474fde*/
      SaveLoad_AdvanceBufferOffset(SaveLoad_CurrentSavegame, v17); /*0x474fed*/
    }
    return; /*0x474fdb*/
  }
  if ( !*Dst && LOBYTE(SaveLoad_CurrentSavegame[1].createdObjectList.next) >= 0x4Cu ) /*0x475009*/
    *Dst = (Ni2DBuffer *)1; /*0x47500b*/
}
