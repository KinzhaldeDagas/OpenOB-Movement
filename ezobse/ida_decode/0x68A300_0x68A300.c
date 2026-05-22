// 0x68A300 @ 0x68A300
double __thiscall sub_68A300(float ***this, TESObjectREFR *arg0, float a3)
{
  _DWORD *v5; // eax
  float **v6; // ecx
  float *v7; // eax
  float *v8; // edi
  float *v9; // eax
  double v10; // st5
  double v11; // st6
  float **v12; // ecx
  float *v13; // eax
  double v14; // st7
  float v15; // eax
  float *(__thiscall *GetPos)(TESObjectREFR *); // eax
  float *v17; // eax
  double v18; // st7
  TESObjectCELL *ParentCell; // eax
  TESForm *v20; // ebp
  TESWorldSpace *WorldSpace; // eax
  TESWorldSpace *CurrentWorldspace; // edi
  float *v23; // eax
  TESWorldSpace *v24; // eax
  TESObjectREFR *v25; // edi
  double v26; // st7
  TESWorldSpace *v27; // eax
  TESWorldSpace *v28; // eax
  float v30; // [esp+Ch] [ebp-44h]
  float v31; // [esp+20h] [ebp-30h]
  int v32; // [esp+24h] [ebp-2Ch]
  float v33; // [esp+28h] [ebp-28h]
  int a2; // [esp+2Ch] [ebp-24h] BYREF
  float v35; // [esp+30h] [ebp-20h]
  float v36; // [esp+34h] [ebp-1Ch]
  float v37; // [esp+38h] [ebp-18h] BYREF
  float v38; // [esp+3Ch] [ebp-14h]
  float v39; // [esp+40h] [ebp-10h]
  int v40; // [esp+44h] [ebp-Ch] BYREF
  float v41; // [esp+48h] [ebp-8h]
  float v42; // [esp+4Ch] [ebp-4h]
  float v43; // [esp+54h] [ebp+4h]
  float v44; // [esp+54h] [ebp+4h]
  float v45; // [esp+54h] [ebp+4h]
  int v46; // [esp+54h] [ebp+4h]

  if ( !arg0 ) /*0x68a30f*/
    return 0.0; /*0x68a30f*/
  if ( a3 <= 0.0 ) /*0x68a320*/
    return 0.0; /*0x68a320*/
  if ( !IsWeaponReady(arg0) ) /*0x68a328*/
    return 0.0; /*0x68a328*/
  if ( ((int (__thiscall *)(TESObjectREFR *))arg0->vtbl[2].super.Unk_0C)(arg0) ) /*0x68a33f*/
  {
    v5 = (_DWORD *)((int (__thiscall *)(TESObjectREFR *))arg0->vtbl[2].super.Unk_0C)(arg0); /*0x68a34f*/
    if ( !IsWeaponReady(v5) ) /*0x68a353*/
      return 0.0; /*0x68a6ca*/
  }
  v6 = *(this + 1); /*0x68a360*/
  if ( v6 ) /*0x68a365*/
  {
    sub_68B110(v6); /*0x68a367*/
    v8 = v7; /*0x68a36c*/
  }
  else
  {
    v8 = &Vector3_InitValue_; /*0x68a370*/
  }
  v9 = arg0->vtbl->GetPos(arg0); /*0x68a37f*/
  v37 = *v8 - *v9; /*0x68a387*/
  v38 = v8[1] - v9[1]; /*0x68a391*/
  v39 = v8[2] - v9[2]; /*0x68a39b*/
  v31 = sub_5E65B0(arg0) * flt_B3A4C8; /*0x68a3aa*/
  v10 = v37 * v37; /*0x68a3c2*/
  v43 = v38 * v38 + v10 + v39 * v39; /*0x68a3ca*/
  v44 = sqrt(v43); /*0x68a3d7*/
  v45 = v44 / v31; /*0x68a3e3*/
  v11 = v45; /*0x68a3eb*/
  if ( v45 >= (double)a3 ) /*0x68a3f6*/
  {
    sub_43F350(&v37); /*0x68a42c*/
    GetPos = arg0->vtbl->GetPos; /*0x68a43d*/
    *(float *)&v40 = v37 * v31; /*0x68a44b*/
    v41 = v38 * v31; /*0x68a455*/
    v42 = v31 * v39; /*0x68a45d*/
    v10 = a3; /*0x68a469*/
    v37 = *(float *)&v40 * a3; /*0x68a46f*/
    v11 = v41 * a3; /*0x68a477*/
    v38 = v11; /*0x68a479*/
    v39 = a3 * v42; /*0x68a481*/
    v17 = GetPos(arg0); /*0x68a485*/
    *(float *)&v40 = v37 + *v17; /*0x68a48d*/
    v41 = v17[1] + v38; /*0x68a49c*/
    v18 = v17[2]; /*0x68a4a4*/
    a2 = v40; /*0x68a4a7*/
    v35 = v41; /*0x68a4af*/
    v42 = v18 + v39; /*0x68a4b3*/
    v15 = v42; /*0x68a4b7*/
    v14 = 0.0; /*0x68a4bb*/
  }
  else
  {
    v12 = *(this + 1); /*0x68a3f8*/
    if ( v12 ) /*0x68a3fd*/
      sub_68B110(v12); /*0x68a3ff*/
    else
      v13 = &Vector3_InitValue_; /*0x68a406*/
    v14 = a3 - v45; /*0x68a411*/
    a2 = *(int *)v13; /*0x68a415*/
    v35 = v13[1]; /*0x68a41c*/
    v15 = v13[2]; /*0x68a420*/
  }
  v33 = v14; /*0x68a4bf*/
  v36 = v15; /*0x68a4c3*/
  ParentCell = TESObjectREFR_GetParentCell(arg0); /*0x68a4c7*/
  v20 = (TESForm *)ParentCell; /*0x68a4cc*/
  if ( !ParentCell || !TESObjectCELL_IsInterior(ParentCell) ) /*0x68a4d4*/
  {
    LOBYTE(this) = 0; /*0x68a4eb*/
    v46 = (int)*arg0->vtbl->GetPos(arg0); /*0x68a4f9*/
    v32 = (int)arg0->vtbl->GetPos(arg0)[1]; /*0x68a51c*/
    LODWORD(v31) = (int)v35; /*0x68a524*/
    if ( ((v46 ^ (int)*(float *)&a2) & 0xFFFFF000) != 0 || ((v32 ^ LODWORD(v31)) & 0xFFFFF000) != 0 ) /*0x68a546*/
      LOBYTE(this) = 1; /*0x68a548*/
    if ( !v20 ) /*0x68a54c*/
    {
      WorldSpace = TESObjectREFR_GetWorldSpace(arg0); /*0x68a551*/
      v20 = sub_44A270((TESWorldSpace **)TESDataHandler, *(float *)&a2, v35, WorldSpace, 0); /*0x68a574*/
    }
    if ( (_BYTE)this ) /*0x68a578*/
    {
      if ( !TES->currentInteriorCell ) /*0x68a584*/
      {
        CurrentWorldspace = TES::GetCurrentWorldspace(TES); /*0x68a595*/
        if ( CurrentWorldspace == TESObjectREFR_GetWorldSpace(arg0) ) /*0x68a59e*/
        {
          v30 = flt_A427E4; /*0x68a5a9*/
          v23 = arg0->vtbl->GetPos(arg0); /*0x68a5be*/
          if ( sub_43F7C0((int *)TES, v23, (float *)&a2, (float *)&v40, v30) ) /*0x68a5c7*/
          {
            v24 = TES::GetCurrentWorldspace(TES); /*0x68a5d8*/
            v20 = sub_44A270((TESWorldSpace **)TESDataHandler, *(float *)&v40, v41, v24, 0); /*0x68a603*/
            a2 = v40; /*0x68a609*/
            v35 = v41; /*0x68a60d*/
            v36 = v42; /*0x68a611*/
          }
        }
      }
    }
  }
  v25 = (TESObjectREFR *)((int (__thiscall *)(TESObjectREFR *))arg0->vtbl[2].super.Unk_0C)(arg0); /*0x68a62c*/
  TESObjectREFR_SetPosition(arg0, *(float *)&a2, v35, v36); /*0x68a63e*/
  v26 = flt_A32048; /*0x68a643*/
  sub_4D89D0(flt_A32048); /*0x68a64f*/
  if ( v25 ) /*0x68a656*/
  {
    TESObjectREFR_SetPosition(v25, v33, *(float *)&a2, v35); /*0x68a673*/
    v26 = flt_A32048; /*0x68a678*/
    sub_4D89D0(flt_A32048); /*0x68a684*/
  }
  if ( v20 != (TESForm *)TESObjectREFR_GetParentCell(arg0) ) /*0x68a692*/
  {
    if ( v25 ) /*0x68a696*/
    {
      v27 = TESObjectREFR_GetWorldSpace(v25); /*0x68a69a*/
      sub_4DD4B0((int)this, v10, v11, v26, (Actor *)v25, (TESObjectCELL *)v20, v27); /*0x68a6a2*/
    }
    v28 = TESObjectREFR_GetWorldSpace(arg0); /*0x68a6ac*/
    sub_4DD4B0((int)this, v10, v11, v26, (Actor *)arg0, (TESObjectCELL *)v20, v28); /*0x68a6b4*/
  }
  return v31; /*0x68a6c0*/
}
