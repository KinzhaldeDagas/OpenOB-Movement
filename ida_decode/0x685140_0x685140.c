// 0x685140 @ 0x685140
double __thiscall sub_685140(char *this, TESObjectREFR *arg0, float a3)
{
  _DWORD *v5; // eax
  int v7; // eax
  float v8; // ecx
  float v9; // edx
  float v10; // eax
  char *v11; // esi
  float *v12; // eax
  double v13; // st5
  int v14; // eax
  float v15; // ecx
  float v16; // edx
  float v17; // eax
  float *v18; // eax
  double x; // st7
  TESObjectREFRVtbl *vtbl; // ebx
  TESObjectREFR *v21; // ebx
  bhkCharacterProxy *CharProxy; // eax
  bhkCharacterProxy *v23; // eax
  float a4; // [esp+0h] [ebp-4Ch]
  float v25; // [esp+14h] [ebp-38h]
  float v26; // [esp+18h] [ebp-34h]
  NiPoint3 a2; // [esp+1Ch] [ebp-30h] BYREF
  NiPoint3 v28; // [esp+28h] [ebp-24h] BYREF
  float v29; // [esp+34h] [ebp-18h]
  float v30; // [esp+38h] [ebp-14h]
  float v31; // [esp+3Ch] [ebp-10h]
  float v32; // [esp+40h] [ebp-Ch]
  float v33; // [esp+44h] [ebp-8h]
  float v34; // [esp+48h] [ebp-4h]
  float v35; // [esp+50h] [ebp+4h]
  float v36; // [esp+50h] [ebp+4h]
  float v37; // [esp+50h] [ebp+4h]
  float v38; // [esp+50h] [ebp+4h]
  float v39; // [esp+50h] [ebp+4h]

  if ( !arg0 ) /*0x68514f*/
    return 0.0; /*0x68514f*/
  if ( a3 <= 0.0 ) /*0x685160*/
    return 0.0; /*0x685160*/
  if ( !IsWeaponReady(arg0) ) /*0x685168*/
    return 0.0; /*0x685168*/
  if ( ((int (__thiscall *)(TESObjectREFR *))arg0->vtbl[2].super.Unk_0C)(arg0) ) /*0x68517f*/
  {
    v5 = (_DWORD *)((int (__thiscall *)(TESObjectREFR *))arg0->vtbl[2].super.Unk_0C)(arg0); /*0x68518f*/
    if ( !IsWeaponReady(v5) ) /*0x685193*/
      return 0.0; /*0x685523*/
  }
  if ( !TESObjectREFR_GetParentCell(arg0) ) /*0x6851a2*/
    return sub_68A300(this, (Concurrency::details::SchedulerBase *)arg0, a3); /*0x6851b6*/
  v26 = sub_5E65B0(arg0); /*0x6851cc*/
  v7 = (int)arg0->vtbl->GetPos(arg0); /*0x6851e2*/
  v8 = *(float *)v7; /*0x6851e4*/
  v9 = *(float *)(v7 + 4); /*0x6851e6*/
  v10 = *(float *)(v7 + 8); /*0x6851e9*/
  a2.x = v8; /*0x6851ec*/
  a2.y = v9; /*0x6851f5*/
  a2.z = v10; /*0x6851f9*/
  v11 = (char *)sub_42B410((BSExtraData *)(this + 0x14)); /*0x685202*/
  while ( v11 ) /*0x685206*/
  {
    v12 = (float *)sub_6899C0(v11); /*0x68520e*/
    v28.x = a2.x - *v12; /*0x685219*/
    v28.y = a2.y - v12[1]; /*0x685224*/
    v28.z = a2.z - v12[2]; /*0x68522f*/
    v13 = v28.x * v28.x; /*0x685247*/
    v35 = v28.y * v28.y + v13 + v28.z * v28.z; /*0x68524f*/
    v36 = sqrt(v35); /*0x68525c*/
    v25 = v36; /*0x685266*/
    v37 = v36 / v26; /*0x685272*/
    if ( v37 >= (double)a3 ) /*0x685285*/
    {
      v39 = a3; /*0x68537c*/
      a3 = 0.0; /*0x685382*/
      v18 = (float *)sub_6899C0(v11); /*0x685386*/
      v28.x = *v18 - a2.x; /*0x685395*/
      v28.y = v18[1] - a2.y; /*0x6853a0*/
      v28.z = v18[2] - a2.z; /*0x6853ab*/
      sub_43F350(&v28.x); /*0x6853af*/
      v29 = v28.x * v26; /*0x6853c4*/
      v30 = v28.y * v26; /*0x6853ce*/
      v31 = v26 * v28.z; /*0x6853d6*/
      v32 = v29 * v39; /*0x6853e8*/
      v33 = v30 * v39; /*0x6853f2*/
      v34 = v39 * v31; /*0x6853fa*/
      v29 = v32 + a2.x; /*0x685406*/
      a2.x = v29; /*0x685412*/
      v30 = v33 + a2.y; /*0x68541a*/
      a2.y = v30; /*0x685426*/
      v31 = v34 + a2.z; /*0x68542e*/
      x = arg0->member.rot.x; /*0x685436*/
      a2.z = v31; /*0x685439*/
      if ( x != dbl_A3A5B0 ) /*0x685448*/
      {
        vtbl = arg0->vtbl; /*0x68544a*/
        a4 = sub_683CB0(&v28.x); /*0x685456*/
        vtbl[1].super.MarkAsModified((TESForm *)arg0, LODWORD(a4)); /*0x685461*/
      }
      *((float *)this + 7) = flt_A32048; /*0x685469*/
      *((float *)this + 9) = 0.0; /*0x68546e*/
      break; /*0x68546e*/
    }
    v14 = sub_6899C0(v11); /*0x68528d*/
    v15 = *(float *)v14; /*0x685292*/
    v16 = *(float *)(v14 + 4); /*0x685294*/
    v17 = *(float *)(v14 + 8); /*0x685297*/
    a2.x = v15; /*0x68529a*/
    a2.y = v16; /*0x6852a1*/
    a2.z = v17; /*0x6852a5*/
    sub_68C170((int *)this + 5, v11); /*0x6852a9*/
    v11 = (char *)sub_42B410((BSExtraData *)(this + 0x14)); /*0x6852bd*/
    a3 = a3 - v37; /*0x6852c1*/
    if ( !v11 ) /*0x6852c5*/
    {
      sub_68B4F0((int *)this, v13, v37, (float ***)arg0); /*0x6852ce*/
      v11 = (char *)sub_42B410((BSExtraData *)(this + 0x14)); /*0x6852da*/
      if ( !v11 ) /*0x6852de*/
      {
        if ( sub_68A140(this) ) /*0x6852e6*/
        {
          v38 = sub_6899D0((float *)this); /*0x6852f6*/
          if ( v38 > 0.0 ) /*0x685309*/
          {
            if ( v25 < (double)v38 ) /*0x685318*/
              v38 = v25; /*0x68531a*/
            sub_43F350(&v28.x); /*0x685326*/
            NiPoint3::MutliplyByValue(&v28, v38); /*0x685339*/
            a2.x = v28.x + a2.x; /*0x685346*/
            a2.y = v28.y + a2.y; /*0x685352*/
            a2.z = v28.z + a2.z; /*0x68535e*/
          }
        }
      }
    }
    if ( 0.0 == a3 ) /*0x685371*/
      break; /*0x685371*/
  }
  TESObjectREFR_SetPosition(arg0, a2.x, a2.y, a2.z); /*0x685471*/
  v21 = (TESObjectREFR *)((int (__thiscall *)(TESObjectREFR *))arg0->vtbl[2].super.Unk_0C)(arg0); /*0x68549d*/
  if ( v21 ) /*0x6854a1*/
  {
    TESObjectREFR_SetPosition(v21, a2.x, a2.y, a2.z); /*0x6854be*/
    CharProxy = MobileObject_GetCharProxy((MobileObject *)v21); /*0x6854c5*/
    if ( CharProxy ) /*0x6854cc*/
      sub_452A10(CharProxy, &a2); /*0x6854d5*/
  }
  v23 = MobileObject_GetCharProxy((MobileObject *)arg0); /*0x6854dc*/
  if ( v23 ) /*0x6854e3*/
    sub_452A10(v23, &a2); /*0x6854ec*/
  if ( !v11 ) /*0x6854f3*/
  {
    ((void (__thiscall *)(TESObjectREFR *, int))arg0->vtbl->Unk_60)(arg0, 1); /*0x685501*/
    if ( *(this + 0x2C) < 0 ) /*0x685507*/
      (*(void (__thiscall **)(char *, int))(*(_DWORD *)this + 0x30))(this, 1); /*0x685513*/
  }
  return a3; /*0x6851bb*/
}
