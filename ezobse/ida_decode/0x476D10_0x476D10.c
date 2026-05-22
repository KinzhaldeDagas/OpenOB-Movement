// 0x476D10 @ 0x476D10
// ActorAnimData update tick: drains deferred KF install list while under animation-load budget, refreshes delayed power-attack lists, frees inactive AnimIdle objects, and advances/plays active slots.
int __userpurge sub_476D10@<eax>(
        AnimSequenceSingle *this@<ecx>,
        int edi0@<edi>,
        double st5_0@<st2>,
        double st6_0@<st1>,
        double st7_0@<st0>,
        int a6,
        float a7,
        float a8)
{
  _DWORD *v9; // eax
  int v10; // eax
  int v11; // ecx
  TESObjectREFR *v12; // ebx
  int **v13; // ebx
  int v14; // edi
  int *v15; // eax
  int v16; // ecx
  NiAVObject *v17; // ecx
  bool v18; // zf
  double v19; // st4
  int i; // edi
  int v22; // ebx
  int v23; // eax
  int v24; // ebx
  int v25; // eax
  int v26; // ecx
  int v27; // edi
  double v28; // st4
  int v29; // eax
  int v30; // ecx
  double v31; // st4
  int v32; // ecx
  double v33; // st4
  double v34; // st4
  bool v35; // c0
  bool v36; // c3
  int v37; // eax
  int v38; // ecx
  double v39; // st4
  int v40; // ecx
  double v41; // st4
  double v42; // st4
  int v43; // eax
  int v44; // ecx
  double v45; // st4
  int v46; // ecx
  double v47; // st4
  int v48; // ecx
  double v49; // st4
  int v50; // ecx
  double v51; // st4
  double v52; // st4
  double v53; // st4
  int v54; // eax
  int v55; // ecx
  double v56; // st4
  int v57; // ecx
  double v58; // st4
  double v59; // st4
  double v60; // st4
  __int16 a2a; // [esp+4h] [ebp-90h]
  int a2; // [esp+4h] [ebp-90h]
  int a2b; // [esp+4h] [ebp-90h]
  int v64; // [esp+1Ch] [ebp-78h]
  int v65; // [esp+20h] [ebp-74h]
  float v66; // [esp+24h] [ebp-70h]
  double v67[10]; // [esp+28h] [ebp-6Ch] BYREF
  int v68[6]; // [esp+7Ch] [ebp-18h]

  if ( *((_DWORD *)this + 0x2E) || *((_DWORD *)this + 0x2D) ) /*0x476d27*/
  {
    while ( dword_B33C28 < (unsigned int)dword_B06548 ) /*0x476d30*/
    {
      ActorAnimData_InstallKFModel(this, *((_DWORD *)this + 0x2D), 0); /*0x476d4c*/
      v9 = *((_DWORD **)this + 0x2E); /*0x476d51*/
      if ( v9 ) /*0x476d59*/
      {
        *((_DWORD *)this + 0x2E) = v9[1]; /*0x476d5e*/
        *((_DWORD *)this + 0x2D) = *v9; /*0x476d67*/
        FormHeapFree((unsigned int)v9); /*0x476d6d*/
      }
      else
      {
        *((_DWORD *)this + 0x2D) = 0; /*0x476d77*/
      }
      if ( !sub_471730(this) ) /*0x476d83*/
        break; /*0x476d83*/
      ++dword_B33C28; /*0x476d8c*/
    }
  }
  else
  {
    v10 = *((_DWORD *)this + 0x32); /*0x476d95*/
    if ( v10 ) /*0x476d9d*/
    {
      v11 = *(_DWORD *)(v10 + 0x58); /*0x476d9f*/
      if ( v11 ) /*0x476da4*/
      {
        if ( (*(int (__thiscall **)(int))(*(_DWORD *)v11 + 0x2D0))(v11) == 0xFFFFFFFF && !*((_DWORD *)this + 0x2B) ) /*0x476db5*/
        {
          v12 = *((TESObjectREFR **)this + 0x32); /*0x476dbe*/
          *((_DWORD *)this + 0x32) = 0; /*0x476dc6*/
          sub_471990(this); /*0x476dd0*/
          sub_476410(this, edi0, st5_0, st6_0, st7_0, v12, 1); /*0x476dda*/
        }
      }
    }
  }
  v13 = (int **)((char *)this + 0xD4); /*0x476ddf*/
  v14 = 2; /*0x476de5*/
  do /*0x476e18*/
  {
    v15 = *v13; /*0x476df0*/
    if ( !*v13 ) /*0x476df4*/
      goto LABEL_21; /*0x476df4*/
    v16 = v15[4]; /*0x476df6*/
    if ( v16 ) /*0x476dfb*/
    {
      if ( *(_DWORD *)(v16 + 0x44) ) /*0x476dfd*/
        goto LABEL_21; /*0x476e01*/
    }
    else if ( !*v15 ) /*0x476e08*/
    {
      goto LABEL_21; /*0x476e08*/
    }
    sub_472ED0(this, v13); /*0x476e0d*/
LABEL_21:
    ++v13; /*0x476e12*/
    --v14; /*0x476e15*/
  }
  while ( v14 ); /*0x476e18*/
  v17 = *((NiAVObject **)this + 1); /*0x476e1a*/
  if ( !v17 ) /*0x476e1f*/
    JUMPOUT(0x477B2E); /*0x477b2e*/
  v18 = *((_BYTE *)this + 0x90) == 5; /*0x476e25*/
  *(_DWORD *)this = 1; /*0x476e2c*/
  *((float *)this + 3) = Vector3_InitValue_; /*0x476e38*/
  *((float *)this + 4) = *(&Vector3_InitValue_ + 1); /*0x476e40*/
  *((float *)this + 5) = dword_B3F9B0; /*0x476e49*/
  if ( !v18 ) /*0x476e4c*/
  {                                             // ModernWindowsCompatible/TragicEngineFix merge: pre-sample hook site. ESI is ActorAnimData*; rebase ActorAnimData+0x94 and active BSAnimGroupSequence+0x48 offsets before active-slot sampling.
    for ( i = 0; i < 5; ++i ) /*0x476e86*/
    {
      v22 = AnimKey_GetGroupID(*((_WORD *)this + i + 0x1E)); /*0x476ea1*/
      v23 = AnimKey_GetGroupID(*((_WORD *)this + i + 0x38)); /*0x476ea3*/
      if ( v22 == 0xFF && v23 != 0xFF ) /*0x476eb5*/
      {
        *((_DWORD *)this + i + 0x17) = *((_DWORD *)this + i + 0x1F); /*0x476ebb*/
        v24 = *((unsigned __int16 *)this + i + 0x38); /*0x476ebf*/
        if ( (_WORD)v24 != 0xFF ) /*0x476ec9*/
        {
          if ( sub_470960(*((_DWORD **)this + 0x27), v24, (_DWORD *)v67 + 1) ) /*0x476ed7*/
          {
            v25 = (*(int (__usercall **)@<eax>(_DWORD@<ecx>, unsigned int, double@<st0>, double@<st1>, double@<st2>))(*(_DWORD *)HIDWORD(v67[0]) + 0x10))( /*0x476eeb*/
                    HIDWORD(v67[0]),
                    0xFFFFFFFF,
                    st7_0,
                    st6_0,
                    st5_0);
            ActorAnimData_PlaySequence(this, v25, *(float *)&v24, 0xFFFFFFFF); /*0x476ef3*/
          }
        }
        a2a = *((_WORD *)this + i + 0x1E); /*0x476efd*/
        *((_WORD *)this + i + 0x38) = 0xFF; /*0x476efe*/
        v22 = AnimKey_GetGroupID(a2a); /*0x476f0d*/
      }
      v26 = *((_DWORD *)this + i + 0x28); /*0x476f2e*/
      *((float *)&v67[8] + i) = 0.0; /*0x476f35*/
      v68[i] = v26; /*0x476f39*/
      if ( v22 != 0xFF ) /*0x476f3d*/
      {
        if ( v26 ) /*0x476f41*/
          *((float *)&v67[8] + i) = BSAnimGroupSequence_SampleUpdate(v26, *((float *)this + 0x25)); /*0x476f52*/
      }
    }
    if ( a8 != flt_A30634 ) /*0x476f74*/
    {
      *((float *)this + 0x25) = a8; /*0x476f78*/
      return NiAVObject_UpdateNiAVObject(*((NiAVObject **)this + 1), a8, 1); /*0x476f90*/
    }
    *((float *)this + 0x25) = *((float *)this + 0x25) + a7;// ModernWindowsCompatible/TragicEngineFix merge: post-increment hook site replaces mov ecx, ebx; sub ecx, 5, rebases ActorAnimData+0x94, then restores the same ECX/flags for following branches. /*0x476fa0*/
    v27 = *((_DWORD *)this + 0x28); /*0x476fc2*/
    v65 = AnimKey_GetGroupID(*((_WORD *)this + 0x1E)); /*0x476fcf*/
    v64 = AnimKey_GetGroupID(*((_WORD *)this + 0x38)); /*0x476fe9*/
    if ( v65 == 0xFF || !v27 ) /*0x476ff5*/
      goto LABEL_96; /*0x476ff5*/
    if ( *((_BYTE *)this + 0x90) == 5 || *((_BYTE *)this + 0x90) != 6 && !*((_BYTE *)this + 0x90) ) /*0x476ffb*/
    {
      *(float *)v67 = *(float *)(v27 + 0x48) - *(float *)(v27 + 0x2C); /*0x477060*/
      *(float *)v67 = *(float *)v67 - a7; /*0x47706b*/
      *(float *)(v27 + 0x48) = *(float *)v67 + *(float *)(v27 + 0x2C); /*0x477076*/
      return def_4770CD(a6, LODWORD(a7), LODWORD(a8)); /*0x477079*/
    }
    if ( *(_DWORD *)(v27 + 0x44) != 1 ) /*0x47701c*/
      goto LABEL_96; /*0x47701c*/
    if ( (unsigned int)(v65 - 3) > 0xD ) /*0x477028*/
    {
      if ( (unsigned int)(v65 - 0x11) > 9 ) /*0x477084*/
      {
LABEL_53:
        switch ( *(_DWORD *)(0x24 * v65 + 0xB102EC) ) /*0x4770cd*/
        {
          case 0: /*0x4770cd*/
          case 1: /*0x4770cd*/
            if ( *(_DWORD *)(v27 + 0x24) ) /*0x4772c6*/
            {
              if ( !*((_DWORD *)this + 0x12) ) /*0x477414*/
              {
                v57 = *(_DWORD *)(v27 + 0x68); /*0x47741e*/
                *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x477429*/
                v67[0] = *(float *)v67; /*0x477431*/
                v58 = TESAnimGroup_GetRequiredNoteTime(v57, 0); /*0x477435*/
                if ( v58 < v67[0] ) /*0x477443*/
                  *((_DWORD *)this + 0x12) = 1; /*0x477445*/
              }
              v46 = *(_DWORD *)(v27 + 0x68); /*0x47745e*/
              a2 = 1; /*0x477461*/
              *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x477463*/
              if ( v64 != 0xFF ) /*0x47746b*/
              {
LABEL_91:
                v67[0] = *(float *)v67; /*0x47746d*/
                v59 = TESAnimGroup_GetRequiredNoteTime(v46, a2); /*0x477471*/
                if ( v59 > v67[0] ) /*0x47747f*/
                  goto LABEL_96; /*0x47747f*/
LABEL_92:
                *((_DWORD *)this + 0x17) = *((_DWORD *)this + 0x1F); /*0x477481*/
                ActorAnimData_PlayEncodedGroup( /*0x477493*/
                  (_DWORD **)this,
                  (_DWORD *)*((unsigned __int16 *)this + 0x38),
                  0xFFFFFFFF);
                *((_WORD *)this + 0x38) = 0xFF; /*0x477498*/
                return def_4770CD(a6, LODWORD(a7), LODWORD(a8)); /*0x47749f*/
              }
              v67[0] = *(float *)v67; /*0x4774a1*/
              v60 = TESAnimGroup_GetRequiredNoteTime(v46, 1); /*0x4774a5*/
              v35 = v60 < v67[0]; /*0x4774aa*/
              v36 = v60 == v67[0]; /*0x4774aa*/
            }
            else
            {
              while ( *((int *)this + 0x12) < 1 ) /*0x4772d5*/
              {
                v48 = *(_DWORD *)(v27 + 0x68); /*0x4772ed*/
                a2b = *((_DWORD *)this + 0x12); /*0x4772f0*/
                *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x4772f1*/
                v67[0] = *(float *)v67; /*0x4772f9*/
                v49 = TESAnimGroup_GetRequiredNoteTime(v48, a2b); /*0x4772fd*/
                if ( v49 >= v67[0] ) /*0x47730b*/
                  break; /*0x47730b*/
                if ( *((_DWORD *)this + 0x12) <= 1u ) /*0x477319*/
                  *((_DWORD *)this + 0x12) = 1; /*0x47731f*/
              }
              v50 = *(_DWORD *)(v27 + 0x68); /*0x47733a*/
              *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x47733f*/
              if ( v64 != 0xFF ) /*0x477347*/
              {
                v67[0] = *(float *)v67; /*0x477349*/
                v51 = TESAnimGroup_GetRequiredNoteTime(v50, 1); /*0x47734d*/
                if ( v51 <= v67[0] ) /*0x47735b*/
                  goto LABEL_92; /*0x47735b*/
LABEL_96:
                JUMPOUT(0x4774BD); /*0x4774bd*/
              }
              v67[0] = *(float *)v67; /*0x477384*/
              v52 = TESAnimGroup_GetRequiredNoteTime(v50, 1); /*0x477388*/
              if ( v52 <= v67[0] && *((_DWORD *)this + 0x17) ) /*0x477398*/
              {
                *((_DWORD *)this + 0x12) = 0; /*0x47739f*/
                *(float *)v67 = -(*(float *)(v27 + 0x30) - *(float *)(v27 + 0x2C)); /*0x4773af*/
                v53 = *(float *)v67; /*0x4773b3*/
                *(float *)v67 = *(float *)(v27 + 0x48) - *(float *)(v27 + 0x2C); /*0x4773bd*/
                *(float *)v67 = v53 + *(float *)v67; /*0x4773c5*/
                *(float *)(v27 + 0x48) = *(float *)v67 + *(float *)(v27 + 0x2C); /*0x4773d0*/
                v54 = *((_DWORD *)this + 0x17); /*0x4773d3*/
                if ( v54 != 0xFFFFFFFF ) /*0x4773da*/
                {
                  *((_DWORD *)this + 0x17) = v54 - 1; /*0x4773e3*/
                  return def_4770CD(a6, LODWORD(a7), LODWORD(a8)); /*0x4773e7*/
                }
                goto LABEL_96; /*0x4773da*/
              }
              v55 = *(_DWORD *)(v27 + 0x68); /*0x4773ef*/
              *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x4773fa*/
              v67[0] = *(float *)v67; /*0x477402*/
              v56 = TESAnimGroup_GetRequiredNoteTime(v55, 1); /*0x477406*/
              v35 = v56 < v67[0]; /*0x47740b*/
              v36 = v56 == v67[0]; /*0x47740b*/
            }
LABEL_94:
            if ( v35 || v36 ) /*0x4774b0*/
            {
              ActorAnimData_StopSlotWithBlendNote((int)this, 0); /*0x4774b8*/
              return def_4770CD(a6, LODWORD(a7), LODWORD(a8)); /*0x4774b9*/
            }
            goto LABEL_96; /*0x4774b3*/
          case 2: /*0x4770cd*/
          case 3: /*0x4770cd*/
          case 5: /*0x4770cd*/
          case 6: /*0x4770cd*/
            v43 = *((_DWORD *)this + 0x12); /*0x477248*/
            if ( v43 < 2 ) /*0x47724f*/
            {
              v44 = *(_DWORD *)(v27 + 0x68); /*0x477254*/
              *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x477261*/
              v67[0] = *(float *)v67; /*0x477269*/
              v45 = TESAnimGroup_GetRequiredNoteTime(v44, v43 + 1); /*0x47726d*/
              if ( v45 < v67[0] ) /*0x47727b*/
                ++*((_DWORD *)this + 0x12); /*0x47727d*/
            }
            v46 = *(_DWORD *)(v27 + 0x68); /*0x477293*/
            a2 = 2; /*0x477296*/
            *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x477298*/
            if ( v64 != 0xFF ) /*0x4772a0*/
              goto LABEL_91; /*0x4772a0*/
            v67[0] = *(float *)v67; /*0x4772b4*/
            v47 = TESAnimGroup_GetRequiredNoteTime(v46, 2); /*0x4772b8*/
            v35 = v47 < v67[0]; /*0x4772bd*/
            v36 = v47 == v67[0]; /*0x4772bd*/
            goto LABEL_94; /*0x4772c1*/
          case 4: /*0x4770cd*/
            v29 = *((_DWORD *)this + 0x12); /*0x4770d4*/
            if ( v29 < 3 ) /*0x4770db*/
            {
              v30 = *(_DWORD *)(v27 + 0x68); /*0x4770e0*/
              *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x4770ed*/
              v67[0] = *(float *)v67; /*0x4770f5*/
              v31 = TESAnimGroup_GetRequiredNoteTime(v30, v29 + 1); /*0x4770f9*/
              if ( v31 < v67[0] ) /*0x477107*/
                ++*((_DWORD *)this + 0x12); /*0x477109*/
            }
            v32 = *(_DWORD *)(v27 + 0x68); /*0x47711f*/
            *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x477124*/
            if ( v64 == 0xFF ) /*0x47712c*/
            {
              v67[0] = *(float *)v67; /*0x477169*/
              v34 = TESAnimGroup_GetRequiredNoteTime(v32, 3); /*0x47716d*/
              v35 = v34 < v67[0]; /*0x477172*/
              v36 = v34 == v67[0]; /*0x477172*/
              goto LABEL_94; /*0x477176*/
            }
            v67[0] = *(float *)v67; /*0x47712e*/
            v33 = TESAnimGroup_GetRequiredNoteTime(v32, 3); /*0x477132*/
            if ( v33 > v67[0] ) /*0x477140*/
              goto LABEL_96; /*0x477140*/
            goto LABEL_92; /*0x477140*/
          case 7: /*0x4770cd*/
            v37 = *((_DWORD *)this + 0x12); /*0x47717b*/
            if ( v37 < 4 ) /*0x477182*/
            {
              v38 = *(_DWORD *)(v27 + 0x68); /*0x477187*/
              *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x477194*/
              v67[0] = *(float *)v67; /*0x47719c*/
              v39 = TESAnimGroup_GetRequiredNoteTime(v38, v37 + 1); /*0x4771a0*/
              if ( v39 < v67[0] ) /*0x4771ae*/
                ++*((_DWORD *)this + 0x12); /*0x4771b0*/
            }
            v40 = *(_DWORD *)(v27 + 0x68); /*0x4771ec*/
            *(float *)v67 = *(float *)(v27 + 0x48) + *((float *)this + 0x25); /*0x4771f1*/
            if ( v64 == 0xFF ) /*0x4771f9*/
            {
              v67[0] = *(float *)v67; /*0x477236*/
              v42 = TESAnimGroup_GetRequiredNoteTime(v40, 4); /*0x47723a*/
              v35 = v42 < v67[0]; /*0x47723f*/
              v36 = v42 == v67[0]; /*0x47723f*/
              goto LABEL_94; /*0x477243*/
            }
            v67[0] = *(float *)v67; /*0x4771fb*/
            v41 = TESAnimGroup_GetRequiredNoteTime(v40, 4); /*0x4771ff*/
            if ( v41 > v67[0] ) /*0x47720d*/
              goto LABEL_96; /*0x47720d*/
            goto LABEL_92; /*0x47720d*/
          default:
            goto LABEL_96;
        }
      }
      *(float *)v67 = *(float *)(v27 + 0x48) - *(float *)(v27 + 0x2C); /*0x47709b*/
      *(float *)v67 = *((float *)this + 0x30) * a7 - a7 + *(float *)v67;// Blended/secondary movement animation path stores offset delta after applying ActorAnimData +0xC0 multiplier to frame delta; final offset is written to NiControllerSequence +0x48 at 0x4770AE. /*0x4770a3*/
      v28 = *(float *)v67; /*0x4770a7*/
    }
    else
    {
      *(float *)v67 = *(float *)(v27 + 0x48) - *(float *)(v27 + 0x2C); /*0x47703f*/
      *(float *)v67 = *((float *)this + 0x2F) * a7 - a7 + *(float *)v67;// Active movement animation path stores offset delta after applying ActorAnimData +0xBC multiplier to frame delta; final offset is written to NiControllerSequence +0x48 at 0x4770AE. /*0x477047*/
      v28 = *(float *)v67; /*0x47704b*/
    }
    *(float *)(v27 + 0x48) = v28 + *(float *)(v27 + 0x2C); /*0x4770ae*/
    goto LABEL_53; /*0x4770ae*/
  }
  v19 = a8; /*0x476e5b*/
  if ( a8 == flt_A30634 ) /*0x476e60*/
    v19 = *((float *)this + 0x25); /*0x476e64*/
  v66 = v19; /*0x476e6a*/
  return NiAVObject_UpdateNiAVObject(v17, v66, 1); /*0x476e7d*/
}
