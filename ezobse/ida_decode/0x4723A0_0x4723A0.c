// 0x4723A0 @ 0x4723A0
// Movement animation vector extraction. Copies ActorAnimData +0x0C/+0x10/+0x14; for non-creature moving ground groups clamps by TESAnimGroup root-motion length (0x51AED0) multiplied by ActorAnimData +0xBC, and blended sequence +0xC0 when ActorAnimData +0xAC is active.
void __userpurge sub_4723A0(float *a1@<ecx>, double a2@<st1>, float *a3, Actor *a4, char a5, char a6)
{
  int v8; // eax
  int v9; // edx
  float v10; // ecx
  float v11; // edx
  float v12; // ecx
  float v13; // edx
  int v15; // eax
  double v16; // st6
  int v17; // eax
  double v18; // st5
  double v19; // st5
  float v20; // ecx
  float v21; // edx
  __int64 v22; // [esp-14h] [ebp-58h]
  float v23; // [esp+4h] [ebp-40h]
  float v24; // [esp+4h] [ebp-40h]
  float v25; // [esp+8h] [ebp-3Ch] BYREF
  float v26; // [esp+Ch] [ebp-38h]
  float v27; // [esp+10h] [ebp-34h]
  _DWORD v28[3]; // [esp+14h] [ebp-30h] BYREF
  _BYTE v29[36]; // [esp+20h] [ebp-24h] BYREF
  float v30; // [esp+4Ch] [ebp+8h]
  float v31; // [esp+4Ch] [ebp+8h]
  float v32; // [esp+4Ch] [ebp+8h]
  float v33; // [esp+4Ch] [ebp+8h]
  float v34; // [esp+4Ch] [ebp+8h]

  v8 = *((_DWORD *)a1 + 1); /*0x4723a6*/
  if ( v8 ) /*0x4723ab*/
  {
    v9 = *((_DWORD *)&Vector3_InitValue_ + 1); /*0x4723bc*/
    *(float *)v28 = Vector3_InitValue_; /*0x4723c2*/
    v10 = dword_B3F9B0; /*0x4723c6*/
    v28[1] = v9; /*0x4723cc*/
    v11 = a1[3]; /*0x4723d0*/
    *(float *)&v28[2] = v10; /*0x4723d3*/
    v12 = a1[4]; /*0x4723d7*/
    v25 = v11; /*0x4723db*/
    v13 = a1[5]; /*0x4723df*/
    v26 = v12; /*0x4723e2*/
    v27 = v13; /*0x4723ea*/
    qmemcpy(v29, (const void *)(v8 + 0x30), sizeof(v29)); /*0x4723f7*/
    if ( Actor_IsCreature(a4) ) /*0x4723ff*/
      goto LABEL_26; /*0x4723ff*/
    if ( !sub_5E05B0(a4) ) /*0x47240e*/
      goto LABEL_26; /*0x47240e*/
    v15 = *((_DWORD *)a1 + 0x28); /*0x47241b*/
    if ( !v15 /*0x47244b*/
      || TESAnimGroup_GetAnimationGroup(*(TESAnimGroup **)(v15 + 0x68)) < 3
      || TESAnimGroup_GetAnimationGroup(*(TESAnimGroup **)(*((_DWORD *)a1 + 0x28) + 0x68)) > 0x10 )
    {
      goto LABEL_26; /*0x47244b*/
    }
    v30 = flt_B33E9C; /*0x472460*/
    v16 = sub_51AED0((float *)*(_DWORD *)(*((_DWORD *)a1 + 0x28) + 0x68)); /*0x472464*/
    v17 = *((_DWORD *)a1 + 0x2B); /*0x47246f*/
    v31 = v16 * a1[0x2F] * v30; /*0x47247b*/
    if ( v17 && *(_DWORD *)(v17 + 0x44) == 1 ) /*0x472485*/
    {
      v23 = flt_B33E9C; /*0x472492*/
      v24 = sub_51AED0((float *)*(_DWORD *)(v17 + 0x68)) * a1[0x30] * v23; /*0x4724a5*/
      if ( v31 >= (double)v24 ) /*0x4724b8*/
      {
        a2 = v31; /*0x4724c6*/
LABEL_13:
        v32 = dbl_A3C800 * a2; /*0x4724c8*/
        if ( a2 > 0.0 ) /*0x4724dd*/
        {
          v18 = v32; /*0x4724ef*/
          if ( v32 < (double)v25 ) /*0x4724f4*/
            v25 = a2; /*0x4724f8*/
          if ( v26 > v18 ) /*0x472509*/
            v26 = a2; /*0x47250d*/
          if ( v27 > v18 ) /*0x47251e*/
            v27 = a2; /*0x472522*/
          v33 = -v18; /*0x47252a*/
          v19 = v33; /*0x47253a*/
          if ( v33 > (double)v25 ) /*0x47253f*/
            v25 = -a2; /*0x472545*/
          if ( v26 < v19 ) /*0x472554*/
            v26 = -a2; /*0x47255a*/
          if ( v27 < v19 ) /*0x472569*/
          {
            a2 = -a2; /*0x47256b*/
            v27 = a2; /*0x47256d*/
          }
        }
LABEL_26:
        if ( a4 ) /*0x472577*/
        {
          switch ( a4->vtbl->super.super.GetSleepState((TESObjectREFR *)a4) ) /*0x472594*/
          {
            case kSitSleep_SittingIn: /*0x472594*/
            case kSitSleep_SittingOut: /*0x472594*/
            case kSitSleep_SleepingIn: /*0x472594*/
            case kSitSleep_SleepingOut: /*0x472594*/
              a4->vtbl->super.super.GetScale((TESObjectREFR *)a4); /*0x4725a5*/
              v34 = a2; /*0x4725a7*/
              v25 = v25 / v34; /*0x4725b9*/
              v26 = v26 / v34; /*0x4725c1*/
              break; /*0x4725c1*/
            default:
              break;
          }
        }
        if ( a6 ) /*0x4725cc*/
          v27 = 0.0; /*0x4725d0*/
        if ( a5 ) /*0x4725d9*/
        {
          HIDWORD(v22) = v28; /*0x4725eb*/
          LODWORD(v22) = v29; /*0x4725f0*/
          sub_710580(v22, 1, (int)&v25, (int)a3); /*0x4725f1*/
        }
        else
        {
          v20 = v26; /*0x47260a*/
          *a3 = v25; /*0x47260e*/
          v21 = v27; /*0x472610*/
          a3[1] = v20; /*0x472614*/
          a3[2] = v21; /*0x472617*/
        }
        return; /*0x4725ff*/
      }
      v31 = v24; /*0x4724bc*/
    }
    a2 = v31; /*0x4724c0*/
    goto LABEL_13; /*0x4724c4*/
  }
}
