// 0x68B640 @ 0x68B640
void __userpurge sub_68B640(int *a1@<ecx>, double st6_0@<st1>, double a3@<st0>, TESChildCELL *a4, float a5)
{
  _DWORD *v7; // eax
  bool v8; // zf
  TESWorldSpace *WorldSpace; // edi
  double v10; // st5
  double v11; // st7
  int (__thiscall *v12)(TESChildCELL *); // eax
  int v13; // eax
  BSExtraData *v14; // ebx
  BSExtraDataVtbl *v15; // edi
  char *v16; // eax
  TESWorldSpace *CurrentWorldspace; // eax
  const char *v18; // eax
  const char *v19; // eax
  float *v20; // eax
  void (__thiscall **v21)(TESChildCELL *, _DWORD); // ebp
  const char *v22; // eax
  float *v23; // eax
  void (__thiscall **vtbl)(TESChildCELL *, _DWORD); // ebp
  const char *v25; // eax
  const char *v26; // eax
  TESObjectREFR *v27; // ebp
  TESObjectCELL *ParentCell; // eax
  TESObjectCELL *v29; // edi
  TESWorldSpace *v30; // eax
  TESWorldSpace *v31; // eax
  double v32; // [esp+4h] [ebp-19Ch]
  double v33; // [esp+Ch] [ebp-194h]
  double a2_4; // [esp+14h] [ebp-18Ch]
  float v35; // [esp+1Ch] [ebp-184h]
  float v36; // [esp+1Ch] [ebp-184h]
  const char *v37; // [esp+1Ch] [ebp-184h]
  float v38; // [esp+30h] [ebp-170h]
  float v39; // [esp+30h] [ebp-170h]
  float v40; // [esp+30h] [ebp-170h]
  float v41; // [esp+30h] [ebp-170h]
  float v42; // [esp+30h] [ebp-170h]
  char v43; // [esp+36h] [ebp-16Ah]
  bool v44; // [esp+37h] [ebp-169h]
  int a2; // [esp+38h] [ebp-168h] BYREF
  float v46; // [esp+3Ch] [ebp-164h]
  float v47; // [esp+40h] [ebp-160h]
  float v48; // [esp+44h] [ebp-15Ch]
  float v49; // [esp+48h] [ebp-158h]
  NiPoint3 v50; // [esp+4Ch] [ebp-154h] BYREF
  float v51; // [esp+58h] [ebp-148h]
  float v52; // [esp+5Ch] [ebp-144h]
  int v53; // [esp+60h] [ebp-140h] BYREF
  float v54; // [esp+64h] [ebp-13Ch]
  float v55; // [esp+68h] [ebp-138h]
  int v56; // [esp+6Ch] [ebp-134h] BYREF
  float v57; // [esp+70h] [ebp-130h]
  float v58; // [esp+74h] [ebp-12Ch]
  int v59; // [esp+78h] [ebp-128h]
  float v60; // [esp+7Ch] [ebp-124h]
  NiPoint3 v61; // [esp+80h] [ebp-120h]
  int v62; // [esp+8Ch] [ebp-114h] BYREF
  float v63; // [esp+90h] [ebp-110h]
  float v64; // [esp+94h] [ebp-10Ch]
  char Format[260]; // [esp+98h] [ebp-108h] BYREF

  if ( a4 ) /*0x68b663*/
  {
    if ( a5 > 0.0 && IsWeaponReady(a4) ) /*0x68b67f*/
    {
      if ( !(*((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0xE0))(a4) /*0x68b6aa*/
        || (v7 = (_DWORD *)(*((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0xE0))(a4), IsWeaponReady(v7)) )
      {
        if ( TESObjectREFR_GetParentCell((TESObjectREFR *)a4) ) /*0x68b6b9*/
        {
          v8 = TES->currentInteriorCell == 0; /*0x68b6df*/
          v59 = 0; /*0x68b6e3*/
          v44 = 0; /*0x68b6eb*/
          if ( v8 ) /*0x68b6f0*/
          {
            WorldSpace = TESObjectREFR_GetWorldSpace((TESObjectREFR *)a4); /*0x68b6ff*/
            v44 = WorldSpace == TES::GetCurrentWorldspace(TES); /*0x68b70a*/
          }
          v52 = 0.0; /*0x68b713*/
          v43 = 0; /*0x68b717*/
          v10 = sub_5E65B0((TESObjectREFR *)a4); /*0x68b71c*/
          v60 = a3; /*0x68b721*/
          v11 = a5; /*0x68b727*/
          v12 = *((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0x5D); /*0x68b72e*/
          v49 = a5; /*0x68b734*/
          v13 = v12(a4); /*0x68b73a*/
          a2 = *(int *)v13; /*0x68b73e*/
          v46 = *(float *)(v13 + 4); /*0x68b745*/
          v14 = (BSExtraData *)(a1 + 5); /*0x68b74c*/
          v47 = *(float *)(v13 + 8); /*0x68b751*/
          v15 = sub_42B410((BSExtraData *)(a1 + 5)); /*0x68b75a*/
          while ( v15 ) /*0x68b762*/
          {
            v43 = sub_68CA20(v15); /*0x68b771*/
            v16 = sub_6899C0((char *)v15); /*0x68b775*/
            v56 = *(int *)v16; /*0x68b781*/
            v57 = *((float *)v16 + 1); /*0x68b788*/
            v58 = *((float *)v16 + 2); /*0x68b78f*/
            if ( v44 ) /*0x68b793*/
            {
              if ( sub_43F7C0((int *)TES, (float *)&a2, (float *)&v56, (float *)&v62, flt_A427E4) ) /*0x68b7b4*/
              {
                CurrentWorldspace = TES::GetCurrentWorldspace(TES); /*0x68b7c5*/
                v59 = (int)sub_44A270((TESWorldSpace **)TESDataHandler, *(float *)&v62, v63, CurrentWorldspace, 0); /*0x68b7f0*/
                v56 = v62; /*0x68b7f8*/
                v57 = v63; /*0x68b7fc*/
                v58 = v64; /*0x68b800*/
              }
            }
            v50.x = *(float *)&a2 - *(float *)&v56; /*0x68b80c*/
            v50.y = v46 - v57; /*0x68b818*/
            v50.z = v47 - v58; /*0x68b824*/
            v48 = v50.y * v50.y + v50.x * v50.x + v50.z * v50.z; /*0x68b844*/
            v48 = sqrt(v48); /*0x68b851*/
            v38 = v48 / v60; /*0x68b867*/
            st6_0 = v49; /*0x68b86b*/
            v10 = v38; /*0x68b86f*/
            if ( v38 > (double)v49 ) /*0x68b87a*/
            {
              if ( srcObj == a4 ) /*0x68ba61*/
              {
                v22 = (const char *)(*((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0x35))(a4); /*0x68ba6d*/
                _sprintf(Format, "Actor '%s' placed along segment.", v22); /*0x68ba7a*/
                Interface_ConsolePrint(Format); /*0x68ba87*/
              }
              v42 = v49; /*0x68ba95*/
              v49 = 0.0; /*0x68ba9b*/
              v23 = (float *)sub_6899C0((char *)v15); /*0x68ba9f*/
              v48 = v23[1] - v46; /*0x68baaf*/
              v51 = v23[2] - v47; /*0x68baba*/
              v50.x = *v23 - *(float *)&a2; /*0x68bac4*/
              v50.y = v48; /*0x68bacc*/
              v50.z = v51; /*0x68bad4*/
              sub_43F350(&v50.x); /*0x68bad8*/
              *(float *)&v53 = v50.x * v60; /*0x68baed*/
              v54 = v50.y * v60; /*0x68baf7*/
              v55 = v60 * v50.z; /*0x68baff*/
              v61.x = *(float *)&v53 * v42; /*0x68bb11*/
              v61.y = v54 * v42; /*0x68bb23*/
              v61.z = v42 * v55; /*0x68bb33*/
              v50 = v61; /*0x68bb3f*/
              *(float *)&v53 = v61.x + *(float *)&a2; /*0x68bb49*/
              a2 = v53; /*0x68bb55*/
              v54 = v61.y + v46; /*0x68bb5f*/
              v46 = v54; /*0x68bb6b*/
              v55 = v61.z + v47; /*0x68bb75*/
              v47 = v55; /*0x68bb7f*/
              v10 = v61.y * v61.y; /*0x68bb89*/
              st6_0 = v61.z * v61.z; /*0x68bb8d*/
              v51 = v61.x * v61.x + v10 + st6_0; /*0x68bb91*/
              v51 = sqrt(v51); /*0x68bb9e*/
              vtbl = (void (__thiscall **)(TESChildCELL *, _DWORD))a4->vtbl; /*0x68bbaa*/
              v52 = v51 + v52; /*0x68bbb1*/
              v11 = sub_683CB0(&v50.x); /*0x68bbbb*/
              v36 = v11; /*0x68bbc0*/
              vtbl[0x7A](a4, LODWORD(v36)); /*0x68bbc8*/
              break; /*0x68bbc8*/
            }
            v52 = v48 + v52; /*0x68b895*/
            a2 = v56; /*0x68b899*/
            v46 = v57; /*0x68b89d*/
            v47 = v58; /*0x68b8a1*/
            if ( v59 ) /*0x68b8a5*/
            {
              if ( srcObj == a4 ) /*0x68b9cd*/
              {
                v19 = (const char *)(*((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0x35))(a4); /*0x68b9d9*/
                _sprintf(Format, "Actor '%s' placed at edge of world.", v19); /*0x68b9e6*/
                Interface_ConsolePrint(Format); /*0x68b9f3*/
              }
              v49 = 0.0; /*0x68b9ff*/
              v20 = (float *)sub_6899C0((char *)v15); /*0x68ba03*/
              v21 = (void (__thiscall **)(TESChildCELL *, _DWORD))((char *)a4->vtbl + 0x1E8); /*0x68ba16*/
              v48 = v20[1] - v46; /*0x68ba1c*/
              v41 = v20[2] - v47; /*0x68ba27*/
              *(float *)&v53 = *v20 - *(float *)&a2; /*0x68ba31*/
              v54 = v48; /*0x68ba39*/
              v55 = v41; /*0x68ba41*/
              v11 = sub_683CB0((float *)&v53); /*0x68ba45*/
              v35 = v11; /*0x68ba4d*/
              (*v21)(a4, LODWORD(v35)); /*0x68ba52*/
              break; /*0x68ba54*/
            }
            sub_68C170(a1 + 5, v15); /*0x68b8ae*/
            v15 = sub_42B410((BSExtraData *)(a1 + 5)); /*0x68b8c2*/
            v49 = v49 - v38; /*0x68b8c6*/
            if ( !v15 ) /*0x68b8ca*/
            {
              if ( srcObj == a4 ) /*0x68b8d6*/
              {
                v18 = (const char *)(*((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0x35))(a4); /*0x68b8e2*/
                _sprintf(Format, "Actor '%s' completed high path.", v18); /*0x68b8ef*/
                Interface_ConsolePrint(Format); /*0x68b8fc*/
              }
              sub_68B4F0(a1, st6_0, (float ***)a4); /*0x68b907*/
              v15 = sub_42B410((BSExtraData *)(a1 + 5)); /*0x68b913*/
              if ( !v15 && sub_68A140(a1) ) /*0x68b91f*/
              {
                v39 = sub_6899D0((float *)a1); /*0x68b933*/
                st6_0 = v39; /*0x68b939*/
                if ( v39 > 0.0 ) /*0x68b946*/
                {
                  v40 = v39 - dbl_A2FC80; /*0x68b94e*/
                  st6_0 = v48; /*0x68b956*/
                  if ( v48 < (double)v40 ) /*0x68b963*/
                    v40 = v48; /*0x68b965*/
                  sub_43F350(&v50.x); /*0x68b971*/
                  NiPoint3::MutliplyByValue(&v50, v40); /*0x68b984*/
                  *(float *)&a2 = v50.x + *(float *)&a2; /*0x68b991*/
                  v46 = v50.y + v46; /*0x68b99d*/
                  v47 = v50.z + v47; /*0x68b9a9*/
                }
              }
            }
            v11 = 0.0; /*0x68b9b1*/
            if ( 0.0 == v49 ) /*0x68b9bc*/
              break; /*0x68b9bc*/
          }
          if ( srcObj == a4 ) /*0x68bbd0*/
          {
            v8 = sub_42B410(v14) == 0; /*0x68bbd9*/
            v25 = "INCOMPLETE"; /*0x68bbdb*/
            if ( v8 ) /*0x68bbe0*/
              v25 = "COMPLETE"; /*0x68bbe2*/
            v11 = v60; /*0x68bc08*/
            v26 = (const char *)(*((int (__thiscall **)(TESChildCELL *, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, _DWORD, const char *))a4->vtbl /*0x68bc0f*/
                                 + 0x35))(
                                  a4,
                                  COERCE_UNSIGNED_INT64(v60),
                                  HIDWORD(COERCE_UNSIGNED_INT64(v60)),
                                  COERCE_UNSIGNED_INT64(v52),
                                  HIDWORD(COERCE_UNSIGNED_INT64(v52)),
                                  COERCE_UNSIGNED_INT64(a5),
                                  HIDWORD(COERCE_UNSIGNED_INT64(a5)),
                                  v25);
            _sprintf( /*0x68bc1f*/
              Format,
              "Actor '%s' with speed %.2f pathed in MiddleHigh %.2f units in delta %.2f. (%s)",
              v26,
              v32,
              v33,
              a2_4,
              v37);
            Interface_ConsolePrint(Format); /*0x68bc2c*/
          }
          TESObjectREFR_SetPosition((TESObjectREFR *)a4, *(float *)&a2, v46, v47); /*0x68bc4f*/
          v27 = (TESObjectREFR *)(*((int (__thiscall **)(TESChildCELL *))a4->vtbl + 0xE0))(a4); /*0x68bc60*/
          if ( v27 ) /*0x68bc64*/
            TESObjectREFR_SetPosition(v27, *(float *)&a2, v46, v47); /*0x68bc81*/
          if ( !v43 /*0x68bca3*/
            || (v14 = (BSExtraData *)TESObjectREFR_GetWorldSpace((TESObjectREFR *)a4),
                v14 != (BSExtraData *)TES::GetCurrentWorldspace(TES)) )
          {
            v10 = flt_A32048; /*0x68bca5*/
            sub_4D89D0(flt_A32048); /*0x68bcb1*/
            if ( v27 ) /*0x68bcb8*/
            {
              v10 = flt_A32048; /*0x68bcba*/
              sub_4D89D0(flt_A32048); /*0x68bcc6*/
            }
          }
          if ( !v15 ) /*0x68bccd*/
            (*((void (__thiscall **)(TESChildCELL *, int))a4->vtbl + 0x60))(a4, 1); /*0x68bcdb*/
          ParentCell = TESObjectREFR_GetParentCell((TESObjectREFR *)a4); /*0x68bcdf*/
          v29 = (TESObjectCELL *)v56; /*0x68bce4*/
          if ( (TESObjectCELL *)v56 != ParentCell ) /*0x68bcea*/
          {
            if ( v27 ) /*0x68bcee*/
            {
              v30 = TESObjectREFR_GetWorldSpace(v27); /*0x68bcf2*/
              sub_4DD4B0((int)v14, v10, st6_0, v11, (Actor *)v27, v29, v30); /*0x68bcfa*/
            }
            v31 = TESObjectREFR_GetWorldSpace((TESObjectREFR *)a4); /*0x68bd04*/
            sub_4DD4B0((int)v14, v10, st6_0, v11, (Actor *)a4, v29, v31); /*0x68bd0c*/
          }
        }
        else
        {
          sub_68A300((float ***)a1, (TESObjectREFR *)a4, a5); /*0x68b6d0*/
        }
      }
    }
  }
}
