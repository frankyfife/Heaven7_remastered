// ==== 406BA3 ====

undefined4 rt_406BA3(void)

{
  int unaff_EBX;
  int unaff_ESI;
  float *unaff_EDI;
  
  *(float *)(unaff_EBX + 0xc) =
       -((unaff_EDI[2] - *(float *)(unaff_ESI + 0x48)) * *(float *)(unaff_ESI + 0x14c) +
         (*unaff_EDI - *(float *)(unaff_ESI + 0x40)) * *(float *)(unaff_ESI + 0x134) +
        (unaff_EDI[1] - *(float *)(unaff_ESI + 0x44)) * *(float *)(unaff_ESI + 0x140));
  return 0x10;
}


// ==== 406BDF ====

void rt_406BDF(void)

{
  float fVar1;
  float fVar2;
  float unaff_ESI;
  float *unaff_EDI;
  
  fVar1 = -((unaff_EDI[2] - *(float *)((int)unaff_ESI + 0x48)) * *(float *)((int)unaff_ESI + 0x14c)
            + (*unaff_EDI - *(float *)((int)unaff_ESI + 0x40)) * *(float *)((int)unaff_ESI + 0x134)
           + (unaff_EDI[1] - *(float *)((int)unaff_ESI + 0x44)) * *(float *)((int)unaff_ESI + 0x140)
           );
  if (((uint)fVar1 & 0x80000000) == 0) {
    return;
  }
  fVar2 = unaff_EDI[4] * *(float *)((int)unaff_ESI + 0x140) +
          unaff_EDI[5] * *(float *)((int)unaff_ESI + 0x14c) +
          unaff_EDI[3] * *(float *)((int)unaff_ESI + 0x134);
  if (((ABS(fVar2) != 0.0) && (fVar1 = fVar1 / fVar2, -1 < (int)fVar1)) &&
     ((int)fVar1 < (int)unaff_EDI[6])) {
    unaff_EDI[7] = unaff_ESI;
    unaff_EDI[6] = fVar1;
    return;
  }
  return;
}


// ==== 406C27 ====

void rt_406C27(void)

{
  float fVar1;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  
  if ((*(uint *)(unaff_EBX + 0xc) & 0x80000000) != 0) {
    fVar1 = *(float *)(unaff_EDI + 0x10) * *(float *)(unaff_ESI + 0x140) +
            *(float *)(unaff_EDI + 0x14) * *(float *)(unaff_ESI + 0x14c) +
            *(float *)(unaff_EDI + 0xc) * *(float *)(unaff_ESI + 0x134);
    if (((ABS(fVar1) != 0.0) && (fVar1 = *(float *)(unaff_EBX + 0xc) / fVar1, -1 < (int)fVar1)) &&
       ((int)fVar1 < *(int *)(unaff_EDI + 0x18))) {
      *(int *)(unaff_EDI + 0x1c) = unaff_ESI;
      *(float *)(unaff_EDI + 0x18) = fVar1;
      return;
    }
  }
  return;
}


// ==== 406E13 ====

void rt_406E13(void)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint extraout_ECX;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar5;
  float10 fVar6;
  
  uVar3 = *(undefined4 *)(unaff_ESI + 0x2c);
  uVar4 = *(undefined4 *)(unaff_ESI + 0x30);
  *(undefined4 *)(unaff_EDI + 0x2c) = *(undefined4 *)(unaff_ESI + 0x28);
  *(undefined4 *)(unaff_EDI + 0x30) = uVar3;
  *(undefined4 *)(unaff_EDI + 0x34) = uVar4;
  if ((*(uint *)(unaff_ESI + 0x18) & 0x801) != 0) {
    *(undefined4 *)(unaff_EBX + 4) = *(undefined4 *)(unaff_ESI + 0x160);
    fVar5 = (float10)*(float *)(unaff_EDI + 0x20);
    fVar6 = (float10)func_0x0040182d();
    fVar1 = *(float *)(unaff_ESI + 0xe4);
    fVar2 = *(float *)(unaff_ESI + 0xec);
    *(int *)(unaff_EBX + 0x10) =
         (int)ROUND(fVar5 * (float10)*(float *)(unaff_ESI + 0xe0) +
                    (float10)*(float *)(unaff_ESI + 0xe8));
    *(int *)(unaff_EBX + 0x14) = (int)ROUND(fVar6 * (float10)fVar1 + (float10)fVar2);
    if ((extraout_ECX & 0x800) != 0) {
      func_0x0040a0e7();
    }
    return;
  }
  uVar3 = *(undefined4 *)(unaff_ESI + 0xf4);
  *(undefined4 *)(unaff_EBX + 0x10) = *(undefined4 *)(unaff_ESI + 0xf0);
  *(undefined4 *)(unaff_EBX + 0x14) = uVar3;
  return;
}


// ==== 406F3C ====

float __fastcall rt_406F3C(float *param_1)

{
  int unaff_ESI;
  
  return ABS((param_1[2] - *(float *)(unaff_ESI + 0x48)) * *(float *)(unaff_ESI + 0x14c) +
             (*param_1 - *(float *)(unaff_ESI + 0x40)) * *(float *)(unaff_ESI + 0x134) +
             (param_1[1] - *(float *)(unaff_ESI + 0x44)) * *(float *)(unaff_ESI + 0x140));
}


// ==== 4070B6 ====

undefined4 rt_4070B6(void)

{
  return 0;
}


// ==== 407040 ====

undefined4 rt_407040(void)

{
  int unaff_EBX;
  undefined4 *unaff_EDI;
  
  *(undefined4 *)(unaff_EBX + 0xc) = *unaff_EDI;
  *(undefined4 *)(unaff_EBX + 0x10) = unaff_EDI[1];
  *(undefined4 *)(unaff_EBX + 0x14) = unaff_EDI[2];
  return 0x18;
}


// ==== 407057 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rt_407057(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float unaff_ESI;
  float *unaff_EDI;
  bool bVar5;
  
  bVar5 = ((uint)unaff_EDI[3] & 0x80000000) == 0;
  fVar1 = -*unaff_EDI;
  if (bVar5) {
    fVar1 = fVar1 + *(float *)((int)unaff_ESI + 0x16c);
  }
  uVar4 = (uint)bVar5;
  fVar1 = fVar1 * (1.0 / unaff_EDI[3]);
  fVar3 = -unaff_EDI[1];
  if (((uint)unaff_EDI[4] & 0x80000000) == 0) {
    uVar4 = uVar4 | 2;
    fVar3 = fVar3 + _DAT_00429b6b;
  }
  fVar3 = fVar3 * (1.0 / unaff_EDI[4]);
  fVar2 = -unaff_EDI[2];
  if (((uint)unaff_EDI[5] & 0x80000000) == 0) {
    uVar4 = uVar4 | 4;
    fVar2 = fVar2 + *(float *)((int)unaff_ESI + 0x16c);
  }
  fVar2 = fVar2 * (1.0 / unaff_EDI[5]);
  if ((int)fVar3 < (int)fVar1) {
    if ((int)fVar3 <= (int)fVar2) {
      uVar4 = uVar4 >> 1 | 2;
      goto LAB_00407164;
    }
  }
  else if ((int)fVar1 < (int)fVar2) {
    uVar4 = uVar4 & 1;
    fVar3 = fVar1;
    goto LAB_00407164;
  }
  uVar4 = (uVar4 >> 2) + 4;
  fVar3 = fVar2;
LAB_00407164:
  fVar1 = SQRT(unaff_EDI[4] * fVar3 * unaff_EDI[4] * fVar3 +
               unaff_EDI[3] * fVar3 * unaff_EDI[3] * fVar3 +
               unaff_EDI[5] * fVar3 * unaff_EDI[5] * fVar3);
  *(uint *)((int)unaff_ESI + 0x174) = uVar4;
  if ((int)fVar1 < (int)unaff_EDI[6]) {
    unaff_EDI[7] = unaff_ESI;
    unaff_EDI[6] = fVar1;
    return;
  }
  return;
}


// ==== 4070C1 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void rt_4070C1(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  bool bVar5;
  
  bVar5 = (*(uint *)(unaff_EDI + 0xc) & 0x80000000) == 0;
  fVar1 = -*(float *)(unaff_EBX + 0xc);
  if (bVar5) {
    fVar1 = fVar1 + *(float *)(unaff_ESI + 0x16c);
  }
  uVar4 = (uint)bVar5;
  fVar1 = fVar1 * (1.0 / *(float *)(unaff_EDI + 0xc));
  fVar3 = -*(float *)(unaff_EBX + 0x10);
  if ((*(uint *)(unaff_EDI + 0x10) & 0x80000000) == 0) {
    uVar4 = uVar4 | 2;
    fVar3 = fVar3 + _DAT_00429b6b;
  }
  fVar3 = fVar3 * (1.0 / *(float *)(unaff_EDI + 0x10));
  fVar2 = -*(float *)(unaff_EBX + 0x14);
  if ((*(uint *)(unaff_EDI + 0x14) & 0x80000000) == 0) {
    uVar4 = uVar4 | 4;
    fVar2 = fVar2 + *(float *)(unaff_ESI + 0x16c);
  }
  fVar2 = fVar2 * (1.0 / *(float *)(unaff_EDI + 0x14));
  if ((int)fVar3 < (int)fVar1) {
    if ((int)fVar3 <= (int)fVar2) {
      uVar4 = uVar4 >> 1 | 2;
      goto LAB_00407164;
    }
  }
  else if ((int)fVar1 < (int)fVar2) {
    uVar4 = uVar4 & 1;
    fVar3 = fVar1;
    goto LAB_00407164;
  }
  uVar4 = (uVar4 >> 2) + 4;
  fVar3 = fVar2;
LAB_00407164:
  fVar1 = *(float *)(unaff_EDI + 0xc) * fVar3;
  fVar2 = *(float *)(unaff_EDI + 0x10) * fVar3;
  fVar3 = *(float *)(unaff_EDI + 0x14) * fVar3;
  fVar1 = SQRT(fVar2 * fVar2 + fVar1 * fVar1 + fVar3 * fVar3);
  *(uint *)(unaff_ESI + 0x174) = uVar4;
  if ((int)fVar1 < *(int *)(unaff_EDI + 0x18)) {
    *(int *)(unaff_EDI + 0x1c) = unaff_ESI;
    *(float *)(unaff_EDI + 0x18) = fVar1;
    return;
  }
  return;
}


// ==== 4071A8 ====

void rt_4071A8(void)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  int unaff_EBX;
  int unaff_EBP;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  
  uVar3 = *(uint *)(unaff_ESI + 0x174);
  *(undefined4 *)(unaff_EDI + 0x2c) = 0;
  *(undefined4 *)(unaff_EDI + 0x30) = 0;
  *(undefined4 *)(unaff_EDI + 0x34) = 0;
  *(int *)(unaff_EDI + 0x2c + (uVar3 >> 1) * 4) =
       (int)(((ulonglong)((uVar3 & 1) != 0) << 0x20 | 0x7f000000) >> 1);
  if ((*(int *)(unaff_EBP + 0x7c) < 2) && ((*(uint *)(unaff_ESI + 0x18) & 1) != 0)) {
    *(undefined4 *)(unaff_EBX + 4) = *(undefined4 *)(unaff_ESI + 0x160);
    fVar5 = (float10)*(float *)(unaff_EDI + 0x28) - (float10)*(float *)(unaff_ESI + 0x178);
    fVar6 = (float10)*(float *)(unaff_EDI + 0x20) - (float10)*(float *)(unaff_ESI + 0x178);
    fVar7 = (float10)fpatan(fVar6,fVar5);
    fVar5 = (float10)fpatan(SQRT(fVar5 * fVar5 + fVar6 * fVar6),
                            (float10)*(float *)(unaff_EDI + 0x24) -
                            (float10)*(float *)(unaff_ESI + 0x178));
    fVar1 = *(float *)(unaff_ESI + 0x17c);
    fVar2 = *(float *)(unaff_ESI + 0xe8);
    *(int *)(unaff_EBX + 0x14) =
         (int)ROUND(fVar5 * (float10)*(float *)(unaff_ESI + 0xe4) +
                    (float10)*(float *)(unaff_ESI + 0xec));
    *(int *)(unaff_EBX + 0x10) = (int)ROUND(fVar7 * (float10)fVar1 + (float10)fVar2);
    return;
  }
  uVar4 = *(undefined4 *)(unaff_ESI + 0xf4);
  *(undefined4 *)(unaff_EBX + 0x10) = *(undefined4 *)(unaff_ESI + 0xf0);
  *(undefined4 *)(unaff_EBX + 0x14) = uVar4;
  return;
}


// ==== 4070BA ====

undefined4 rt_4070BA(void)

{
  return 0x4e7f0000;
}


// ==== 40747E ====

undefined4 rt_40747E(void)

{
  int unaff_EBX;
  int unaff_ESI;
  float *unaff_EDI;
  float10 fVar1;
  float10 fVar2;
  float10 extraout_ST1;
  
  fVar1 = (float10)*unaff_EDI;
  fVar2 = (float10)func_0x0040182d();
  *(float *)(unaff_EBX + 0x18) = (float)extraout_ST1;
  *(float *)(unaff_EBX + 0xc) =
       (float)((fVar2 * fVar2 + fVar1 * fVar1) - (float10)*(float *)(unaff_ESI + 0x178));
  *(float *)(unaff_EBX + 0x10) = (float)fVar2;
  *(float *)(unaff_EBX + 0x14) = (float)fVar1;
  return 0x1c;
}


// ==== 4075DE ====

void rt_4075DE(void)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar5;
  float10 fVar6;
  float10 extraout_ST1;
  float10 fVar7;
  float10 extraout_ST1_00;
  
  fVar5 = (float10)*(float *)(unaff_EDI + 0x20);
  fVar6 = (float10)func_0x0040182d();
  uVar3 = *(uint *)(unaff_ESI + 0x18);
  if ((uVar3 & 0x801) == 0) {
    uVar4 = *(undefined4 *)(unaff_ESI + 0xf4);
    *(undefined4 *)(unaff_EBX + 0x10) = *(undefined4 *)(unaff_ESI + 0xf0);
    *(undefined4 *)(unaff_EBX + 0x14) = uVar4;
  }
  else {
    *(undefined4 *)(unaff_EBX + 4) = *(undefined4 *)(unaff_ESI + 0x160);
    fVar7 = (float10)fpatan(fVar5,fVar6);
    fVar1 = *(float *)(unaff_ESI + 0x17c);
    fVar2 = *(float *)(unaff_ESI + 0xe8);
    *(int *)(unaff_EBX + 0x14) =
         (int)ROUND(extraout_ST1 * (float10)*(float *)(unaff_ESI + 0x180) +
                    (float10)*(float *)(unaff_ESI + 0xec));
    *(int *)(unaff_EBX + 0x10) = (int)ROUND(fVar7 * (float10)fVar1 + (float10)fVar2);
  }
  fVar7 = (float10)0;
  fVar1 = *(float *)(unaff_ESI + 0x174);
  if ((uVar3 & 0x800) != 0) {
    *(float *)(unaff_EDI + 0x2c) = (float)((float10)fVar1 * fVar5);
    *(float *)(unaff_EDI + 0x34) = (float)(fVar6 * (float10)fVar1);
    *(float *)(unaff_EDI + 0x30) = (float)fVar7;
    func_0x0040a0e7();
    fVar7 = (float10)*(float *)(unaff_EDI + 0x30);
  }
  fVar5 = (float10)func_0x00401899();
  *(float *)(unaff_EDI + 0x34) = (float)fVar5;
  *(float *)(unaff_EDI + 0x30) = (float)extraout_ST1_00;
  *(float *)(unaff_EDI + 0x2c) = (float)fVar7;
  return;
}


// ==== 40768C ====

void rt_40768C(void)

{
  undefined4 extraout_EDX;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar1;
  float10 fVar2;
  float10 extraout_ST1;
  float10 fVar3;
  float10 fVar4;
  
  fVar1 = (float10)*(float *)(unaff_EDI + 0x10);
  fVar2 = (float10)func_0x0040183a();
  fVar3 = fVar2 * fVar2 + fVar1 * fVar1;
  fVar2 = fVar1 * (float10)*(float *)(unaff_EBX + 0x14) +
          fVar2 * (float10)*(float *)(unaff_EBX + 0x10);
  fVar1 = fVar2 * fVar2 - fVar3 * (float10)*(float *)(unaff_EBX + 0xc);
  if (((uint)(float)fVar1 & 0x80000000) == 0) {
    fVar1 = SQRT(fVar1);
    fVar3 = -(float10)1 / fVar3;
    fVar4 = fVar3 * (fVar1 + fVar2);
    if (((*(uint *)(unaff_ESI + 0xf8) & 0x80000000) != 0) ||
       (-1 < (int)(float)(fVar4 * (float10)(float)extraout_ST1 +
                         (float10)*(float *)(unaff_EBX + 0x18)))) {
      func_0x00401b5c(extraout_EDX,(int)ROUND((fVar2 - fVar1) * fVar3),(int)ROUND(fVar4));
      return;
    }
  }
  return;
}


// ==== 407849 ====

void rt_407849(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float unaff_ESI;
  float *unaff_EDI;
  
  fVar4 = *(float *)((int)unaff_ESI + 0x48) - unaff_EDI[2];
  fVar3 = *(float *)((int)unaff_ESI + 0x44) - unaff_EDI[1];
  fVar1 = *(float *)((int)unaff_ESI + 0x40) - *unaff_EDI;
  fVar2 = unaff_EDI[5] * fVar4 + unaff_EDI[3] * fVar1 + unaff_EDI[4] * fVar3;
  if ((((((uint)fVar2 & 0x80000000) == 0) &&
       (fVar1 = fVar2 * fVar2 -
                ((fVar4 * fVar4 + fVar3 * fVar3 + fVar1 * fVar1) -
                *(float *)((int)unaff_ESI + 0x170)), ((uint)fVar1 & 0x80000000) == 0)) &&
      (fVar2 = fVar2 - SQRT(fVar1), -1 < (int)fVar2)) && ((int)fVar2 < (int)unaff_EDI[6])) {
    unaff_EDI[6] = fVar2;
    unaff_EDI[7] = unaff_ESI;
    return;
  }
  return;
}


// ==== 4078D7 ====

void rt_4078D7(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float unaff_ESI;
  float *unaff_EDI;
  
  fVar4 = *(float *)((int)unaff_ESI + 0x48) - unaff_EDI[2];
  fVar3 = *(float *)((int)unaff_ESI + 0x44) - unaff_EDI[1];
  fVar1 = *(float *)((int)unaff_ESI + 0x40) - *unaff_EDI;
  fVar2 = unaff_EDI[5] * fVar4 + unaff_EDI[3] * fVar1 + unaff_EDI[4] * fVar3;
  fVar1 = fVar2 * fVar2 -
          ((fVar4 * fVar4 + fVar3 * fVar3 + fVar1 * fVar1) - *(float *)((int)unaff_ESI + 0x170));
  if (((((uint)fVar1 & 0x80000000) == 0) && (fVar2 = SQRT(fVar1) + fVar2, -1 < (int)fVar2)) &&
     ((int)fVar2 < (int)unaff_EDI[6])) {
    unaff_EDI[6] = fVar2;
    unaff_EDI[7] = unaff_ESI;
    return;
  }
  return;
}


// ==== 407959 ====

void __fastcall rt_407959(undefined4 param_1,undefined4 param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int unaff_ESI;
  float *unaff_EDI;
  
  fVar4 = *(float *)(unaff_ESI + 0x48) - unaff_EDI[2];
  fVar3 = *(float *)(unaff_ESI + 0x44) - unaff_EDI[1];
  fVar1 = *(float *)(unaff_ESI + 0x40) - *unaff_EDI;
  fVar2 = unaff_EDI[5] * fVar4 + unaff_EDI[3] * fVar1 + unaff_EDI[4] * fVar3;
  if ((((uint)fVar2 & 0x80000000) == 0) &&
     (fVar1 = fVar2 * fVar2 -
              ((fVar4 * fVar4 + fVar3 * fVar3 + fVar1 * fVar1) - *(float *)(unaff_ESI + 0x170)),
     ((uint)fVar1 & 0x80000000) == 0)) {
    fVar1 = SQRT(fVar1);
    func_0x00401b5c(param_2,(int)ROUND(fVar2 + fVar1),(int)ROUND(fVar2 - fVar1));
    return;
  }
  return;
}


// ==== 4079EE ====

undefined4 rt_4079EE(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int unaff_EBX;
  int unaff_ESI;
  float *unaff_EDI;
  
  fVar3 = *(float *)(unaff_ESI + 0x48) - unaff_EDI[2];
  fVar2 = *(float *)(unaff_ESI + 0x44) - unaff_EDI[1];
  fVar1 = *(float *)(unaff_ESI + 0x40) - *unaff_EDI;
  *(float *)(unaff_EBX + 0x14) = fVar3;
  *(float *)(unaff_EBX + 0x10) = fVar2;
  *(float *)(unaff_EBX + 0xc) = fVar1;
  *(float *)(unaff_EBX + 0x18) =
       (fVar1 * fVar1 - *(float *)(unaff_ESI + 0x170)) + fVar3 * fVar3 + fVar2 * fVar2;
  return 0x1c;
}


// ==== 407A2D ====

void rt_407A2D(void)

{
  float fVar1;
  float fVar2;
  int unaff_EBX;
  undefined4 unaff_ESI;
  int unaff_EDI;
  
  fVar1 = *(float *)(unaff_EBX + 0x14) * *(float *)(unaff_EDI + 0x14) +
          *(float *)(unaff_EBX + 0x10) * *(float *)(unaff_EDI + 0x10) +
          *(float *)(unaff_EBX + 0xc) * *(float *)(unaff_EDI + 0xc);
  if ((((((uint)fVar1 & 0x80000000) == 0) &&
       (fVar2 = fVar1 * fVar1 - *(float *)(unaff_EBX + 0x18), ((uint)fVar2 & 0x80000000) == 0)) &&
      (fVar1 = fVar1 - SQRT(fVar2), -1 < (int)fVar1)) && ((int)fVar1 < *(int *)(unaff_EDI + 0x18)))
  {
    *(float *)(unaff_EDI + 0x18) = fVar1;
    *(undefined4 *)(unaff_EDI + 0x1c) = unaff_ESI;
    return;
  }
  return;
}


// ==== 407A8D ====

void __fastcall rt_407A8D(undefined4 param_1,undefined4 param_2)

{
  float fVar1;
  float fVar2;
  int unaff_EBX;
  int unaff_EDI;
  
  fVar1 = *(float *)(unaff_EBX + 0x14) * *(float *)(unaff_EDI + 0x14) +
          *(float *)(unaff_EBX + 0x10) * *(float *)(unaff_EDI + 0x10) +
          *(float *)(unaff_EBX + 0xc) * *(float *)(unaff_EDI + 0xc);
  if (((uint)fVar1 & 0x80000000) == 0) {
    fVar2 = fVar1 * fVar1 - *(float *)(unaff_EBX + 0x18);
    if (((uint)fVar2 & 0x80000000) == 0) {
      fVar2 = SQRT(fVar2);
      func_0x00401b5c(param_2,(int)ROUND(fVar1 + fVar2),(int)ROUND(fVar1 - fVar2));
      return;
    }
  }
  return;
}


// ==== 407806 ====

float __fastcall rt_407806(float *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int unaff_ESI;
  
  fVar3 = *(float *)(unaff_ESI + 0x48) - param_1[2];
  fVar2 = *(float *)(unaff_ESI + 0x44) - param_1[1];
  fVar1 = *(float *)(unaff_ESI + 0x40) - *param_1;
  return ABS(SQRT(fVar1 * fVar1 + fVar3 * fVar3 + fVar2 * fVar2) - *(float *)(unaff_ESI + 0x164));
}


// ==== 407789 ====

float __fastcall rt_407789(undefined4 param_1,float *param_2)

{
  int unaff_ESI;
  
  return param_2[3] + param_2[2] * *(float *)(unaff_ESI + 0x48) +
         param_2[1] * *(float *)(unaff_ESI + 0x44) + *param_2 * *(float *)(unaff_ESI + 0x40);
}


// ==== 40A196 ====

void rt_40A196(void)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  undefined4 uVar4;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  float10 fVar9;
  float10 fVar10;
  
  fVar6 = (float10)*(float *)(unaff_EDI + 0x20) - (float10)*(float *)(unaff_ESI + 0x40);
  uVar3 = *(uint *)(unaff_ESI + 0x18);
  fVar7 = (float10)*(float *)(unaff_EDI + 0x28) - (float10)*(float *)(unaff_ESI + 0x48);
  fVar8 = (float10)*(float *)(unaff_EDI + 0x24) - (float10)*(float *)(unaff_ESI + 0x44);
  if ((uVar3 & 0x801) != 0) {
    *(undefined4 *)(unaff_EBX + 4) = *(undefined4 *)(unaff_ESI + 0x160);
    fVar9 = (float10)*(float *)(unaff_ESI + 0x130) * fVar6 +
            (float10)*(float *)(unaff_ESI + 0x13c) * fVar8 +
            (float10)*(float *)(unaff_ESI + 0x148) * fVar7;
    fVar10 = (float10)*(float *)(unaff_ESI + 0x144) * fVar8 +
             (float10)*(float *)(unaff_ESI + 0x138) * fVar6 +
             (float10)*(float *)(unaff_ESI + 0x150) * fVar7;
    if ((uVar3 & 0x800) != 0) {
      uRam00429cc0 = 0x3f800000;
      uRam00429ccc = 0x3f800000;
      uRam00429cc4 = 0;
      uRam00429cc8 = 0;
      uRam00429cd0 = 0;
      uRam00429cd4 = 0;
    }
    fVar5 = (float10)fpatan(fVar9,fVar10);
    fVar9 = (float10)fpatan(SQRT(fVar10 * fVar10 + fVar9 * fVar9),
                            (float10)*(float *)(unaff_ESI + 0x140) * fVar8 +
                            (float10)*(float *)(unaff_ESI + 0x134) * fVar6 +
                            (float10)*(float *)(unaff_ESI + 0x14c) * fVar7);
    fVar1 = *(float *)(unaff_ESI + 0x178);
    fVar2 = *(float *)(unaff_ESI + 0xec);
    *(int *)(unaff_EBX + 0x10) =
         (int)ROUND(fVar5 * (float10)*(float *)(unaff_ESI + 0x174) +
                    (float10)*(float *)(unaff_ESI + 0xe8));
    *(int *)(unaff_EBX + 0x14) = (int)ROUND(fVar9 * (float10)fVar1 + (float10)fVar2);
    fVar9 = (float10)*(float *)(unaff_ESI + 0x16c);
    *(int *)(unaff_EBX + 0x14) = *(int *)(unaff_EBX + 0x14) + 0x400000;
    *(float *)(unaff_EDI + 0x2c) = (float)(fVar6 * fVar9);
    *(float *)(unaff_EDI + 0x34) = (float)(fVar7 * fVar9);
    *(float *)(unaff_EDI + 0x30) = (float)(fVar9 * fVar8);
    if ((uVar3 & 0x800) != 0) {
      func_0x0040d0f4();
      func_0x0040a0e7();
    }
    return;
  }
  uVar4 = *(undefined4 *)(unaff_ESI + 0xf4);
  *(undefined4 *)(unaff_EBX + 0x10) = *(undefined4 *)(unaff_ESI + 0xf0);
  *(undefined4 *)(unaff_EBX + 0x14) = uVar4;
  fVar9 = (float10)*(float *)(unaff_ESI + 0x16c);
  *(float *)(unaff_EDI + 0x2c) = (float)(fVar6 * fVar9);
  *(float *)(unaff_EDI + 0x34) = (float)(fVar7 * fVar9);
  *(float *)(unaff_EDI + 0x30) = (float)(fVar9 * fVar8);
  return;
}


// ==== 40AD7A ====

void rt_40AD7A(void)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar5;
  float10 fVar6;
  float10 fVar7;
  float10 fVar8;
  float10 fVar9;
  float10 fVar10;
  
  uVar3 = *(undefined4 *)(unaff_ESI + 0x2c);
  uVar4 = *(undefined4 *)(unaff_ESI + 0x30);
  *(undefined4 *)(unaff_EDI + 0x2c) = *(undefined4 *)(unaff_ESI + 0x28);
  *(undefined4 *)(unaff_EDI + 0x30) = uVar3;
  *(undefined4 *)(unaff_EDI + 0x34) = uVar4;
  *(undefined4 *)(unaff_EBX + 4) = *(undefined4 *)(unaff_ESI + 0x160);
  fVar5 = (float10)*(float *)(unaff_EDI + 0x20);
  fVar6 = (float10)func_0x0040182d();
  fVar7 = (float10)*(float *)(unaff_ESI + 0x188) - fVar5;
  fVar8 = (float10)*(float *)(unaff_ESI + 0x18c) - fVar6;
  fVar1 = (float)(SQRT(fVar8 * fVar8 + fVar7 * fVar7) * (float10)fRam00429fe6);
  fVar9 = (float10)fpatan(fVar7,fVar8);
  fVar5 = (float10)*(float *)(unaff_ESI + 400) - fVar5;
  fVar6 = (float10)*(float *)(unaff_ESI + 0x194) - fVar6;
  fVar2 = (float)(SQRT(fVar6 * fVar6 + fVar5 * fVar5) * (float10)fRam00429fe6);
  fVar10 = (float10)fpatan(fVar5,fVar6);
  fVar7 = (float10)fsin(((float10)*(float *)(unaff_ESI + 0x17c) + (float10)fVar1) *
                        (float10)fRam00429fda);
  fVar8 = (float10)fcos(fVar7 + (float10)(float)fVar9);
  fVar6 = (float10)fsin(fVar7 + (float10)(float)fVar9);
  fVar7 = (float10)fsin(((float10)*(float *)(unaff_ESI + 0x184) + (float10)fVar2) *
                        (float10)fRam00429fde);
  fVar5 = (float10)fcos(fVar7 + (float10)(float)fVar10);
  fVar9 = (float10)fsin(fVar7 + (float10)(float)fVar10);
  fVar10 = (float10)fsin(((float10)*(float *)(unaff_ESI + 0x17c) + (float10)fVar2) *
                         (float10)fRam00429fee);
  fVar7 = (float10)fRam00429fea;
  *(int *)(unaff_EBX + 0x10) =
       (int)ROUND((fVar10 + fVar7) *
                  (fVar9 * (float10)fVar2 + fVar6 * (float10)fVar1) * (float10)fRam00429fe2);
  *(int *)(unaff_EBX + 0x14) =
       (int)ROUND((fVar5 * (float10)fVar2 + fVar8 * (float10)fVar1) * (fVar10 + fVar7) *
                  (float10)fRam00429fe2);
  return;
}


// ==== 40A6CD ====

float __fastcall rt_40A6CD(float *param_1)

{
  float fVar1;
  int unaff_ESI;
  float10 fVar2;
  float10 fVar3;
  float10 extraout_ST1;
  
  fVar2 = (float10)*param_1;
  fVar3 = (float10)func_0x0040182d();
  fVar1 = (float)extraout_ST1;
  fVar2 = fVar2 * fVar2 + fVar3 * fVar3;
  if ((-1 < (int)fVar1) && ((int)fVar1 <= *(int *)(unaff_ESI + 0x16c))) {
    return (float)ABS((SQRT(fVar2) - (float10)*(float *)(unaff_ESI + 0x168)) *
                      (float10)*(float *)(unaff_ESI + 0xf8));
  }
  return (float)ABS(SQRT((float10)fVar1 * (float10)fVar1 + fVar2) -
                    (float10)*(float *)(unaff_ESI + 0x164));
}


// ==== 408CA3 ====

float __fastcall rt_408CA3(undefined4 param_1,float *param_2)

{
  int unaff_ESI;
  
  return param_2[3] + param_2[2] * *(float *)(unaff_ESI + 0x48) +
         param_2[1] * *(float *)(unaff_ESI + 0x44) + *param_2 * *(float *)(unaff_ESI + 0x40);
}


// ==== 4088A5 ====

void rt_4088A5(void)

{
  func_0x004088d2();
  func_0x004088d2();
  return;
}


// ==== 408412 ====

void __fastcall rt_408412(undefined4 param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  uint uVar15;
  uint extraout_ECX;
  uint uVar16;
  int extraout_EDX;
  uint *unaff_EBX;
  uint *puVar17;
  uint unaff_ESI;
  int unaff_EDI;
  bool bVar18;
  undefined4 uStack_8;
  
  fVar9 = *(float *)(unaff_EDI + 0x28) - *(float *)(param_2 + 0x48);
  fVar13 = *(float *)(unaff_EDI + 0x24) - *(float *)(param_2 + 0x44);
  fVar8 = *(float *)(unaff_EDI + 0x20) - *(float *)(param_2 + 0x40);
  fVar1 = SQRT(fVar8 * fVar8 + fVar13 * fVar13 + fVar9 * fVar9);
  if ((int)fVar1 <= *(int *)(param_2 + 0xb4)) {
    fVar11 = 1.0 / fVar1;
    fVar12 = (*(float *)(param_2 + 0xb4) - fVar1) * *(float *)(param_2 + 0xb8);
    fVar10 = -(*(float *)(unaff_EDI + 0x2c) * fVar11 * fVar8 +
              *(float *)(unaff_EDI + 0x34) * fVar9 * fVar11 +
              *(float *)(unaff_EDI + 0x30) * fVar13 * fVar11);
    if (((uint)fVar10 & 0x80000000) == 0) {
      uVar15 = unaff_ESI;
      for (puVar17 = *(uint **)(param_2 + 0xc4); (int)puVar17[1] <= (int)fVar1;
          puVar17 = (uint *)((int)puVar17 + puVar17[2])) {
        uVar16 = *puVar17;
        bVar18 = uVar16 < uVar15;
        if ((uVar16 != uVar15) &&
           ((**(code **)(uVar16 + 0xa8))(), uVar15 = extraout_ECX, param_2 = extraout_EDX, bVar18))
        {
          *(uint **)(extraout_EDX + 200) = puVar17;
          *unaff_EBX = *unaff_EBX | *(uint *)(extraout_EDX + 0xa0);
          return;
        }
      }
      fVar14 = fVar10 * fVar12;
      fVar10 = fVar10 + fVar10;
      fVar1 = *(float *)(unaff_EDI + 0x2c);
      fVar2 = *(float *)(unaff_EDI + 0x30);
      fVar3 = *(float *)(unaff_EDI + 0x34);
      fVar4 = *(float *)(param_2 + 0xac);
      uStack_8 = CONCAT22((short)ROUND(*(float *)(param_2 + 0xa8) * fVar14),
                          (short)ROUND(*(float *)(param_2 + 0xa4) * fVar14));
      unaff_EBX[6] = unaff_EBX[6] + uStack_8;
      fVar5 = *(float *)(unaff_EDI + 0x10);
      fVar6 = *(float *)(unaff_EDI + 0x14);
      fVar7 = *(float *)(unaff_EDI + 0xc);
      unaff_EBX[7] = unaff_EBX[7] + (int)ROUND(fVar14 * fVar4);
      fVar8 = -(fVar7 * (fVar11 * fVar8 + fVar1 * fVar10) +
                fVar6 * (fVar9 * fVar11 + fVar10 * fVar3) +
               fVar5 * (fVar13 * fVar11 + fVar2 * fVar10));
      uVar15 = *(uint *)(unaff_ESI + 0x108);
      if (((uint)fVar8 & 0x80000000) == 0) {
        do {
          uVar16 = uVar15 & 1;
          uVar15 = uVar15 >> 1;
          if (uVar16 != 0) {
            fVar12 = fVar12 * fVar8;
          }
          fVar8 = fVar8 * fVar8;
        } while (uVar15 != 0);
        fVar12 = fVar12 * *(float *)(unaff_ESI + 0x104);
        fVar8 = *(float *)(param_2 + 0xa4);
        fVar1 = *(float *)(param_2 + 0xa8);
        fVar9 = *(float *)(param_2 + 0xac);
        if (0x39ffffff < (int)fVar12) {
          *unaff_EBX = *unaff_EBX | *(uint *)(param_2 + 0xbc);
          uStack_8 = CONCAT22((short)ROUND(fVar1 * fVar12),(short)ROUND(fVar8 * fVar12));
          uVar15 = uStack_8 + unaff_EBX[2];
          uVar16 = (int)ROUND(fVar12 * fVar9) + unaff_EBX[3];
          if ((uVar15 & 0xfc00fc00) != 0) {
            if ((uVar15 & 0xfc00) != 0) {
              uVar15 = CONCAT22((short)(uVar15 >> 0x10),0x3ff);
            }
            if ((uVar15 & 0xfc000000) != 0) {
              uVar15 = uVar15 & 0xffff | 0x3ff0000;
            }
          }
          if ((uVar16 & 0xfc00) != 0) {
            uVar16 = CONCAT22((short)(uVar16 >> 0x10),0x3ff);
          }
          unaff_EBX[3] = uVar16;
          unaff_EBX[2] = uVar15;
          *(short *)((int)unaff_EBX + 0xe) = (short)uVar16 + (short)uVar15 + (short)(uVar15 >> 0x10)
          ;
          return;
        }
      }
    }
  }
  return;
}


// ==== 401907 ====

void rt_401907(void)

{
  int *piVar1;
  uint *puVar2;
  uint *extraout_ECX;
  uint *puVar3;
  uint *extraout_EDX;
  int *piVar4;
  int unaff_EBP;
  int unaff_ESI;
  int iVar5;
  ushort *unaff_EDI;
  
  iVar5 = unaff_ESI + *(int *)(unaff_EBP + 0x5c) * -0x20;
  puVar3 = (uint *)((uint)*unaff_EDI * 0x200 + *(int *)(unaff_EBP + 0xc4) + 0x20);
  puVar2 = (uint *)((uint)unaff_EDI[1] * 0x200 + *(int *)(unaff_EBP + 200) + 0x20);
  piVar4 = (int *)0x0;
LAB_004019a3:
  do {
    piVar1 = (int *)*puVar3;
    puVar3 = puVar3 + 1;
  } while (piVar1 < piVar4);
  if (piVar1 != piVar4) goto LAB_004019ae;
  goto LAB_004019b9;
LAB_004019ae:
  do {
    piVar4 = (int *)*puVar2;
    puVar2 = puVar2 + 1;
  } while (piVar4 < piVar1);
  if (piVar4 == piVar1) {
LAB_004019b9:
    if (0x4e800000 < piVar4[1]) {
      func_0x00401bb4();
      return;
    }
    if ((*(uint *)(*piVar4 + 0xd8) & *(uint *)(unaff_EBP + 0x68)) != 0) {
      (**(code **)(*piVar4 + 0xa8))(iVar5);
      puVar2 = extraout_ECX;
      puVar3 = extraout_EDX;
    }
  }
  goto LAB_004019a3;
}


// ==== 4019F0 ====

void __fastcall rt_4019F0(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  uint *puVar3;
  uint *extraout_ECX;
  uint *puVar4;
  uint *extraout_EDX;
  int *piVar5;
  int unaff_EBP;
  ushort *unaff_EDI;
  bool bVar6;
  undefined4 uStack_c0;
  int aiStack_98 [4];
  undefined4 uStack_88;
  undefined4 uStack_84;
  int aiStack_80 [25];
  uint uStack_1c;
  int iStack_18;
  undefined4 uStack_14;
  int *piStack_10;
  undefined4 uStack_c;
  
  iStack_18 = 0x4e800000;
  piStack_10 = aiStack_98;
  uStack_14 = 0;
  aiStack_98[0] = 0;
  if (*(int *)(unaff_EBP + 0x6c) != 0) {
    piStack_10 = aiStack_80;
    uStack_88 = *(undefined4 *)(unaff_EBP + 0x70);
    uStack_84 = *(undefined4 *)(unaff_EBP + 0x74);
    aiStack_80[0] = 0;
    aiStack_98[2] = 0x400000;
    aiStack_98[1] = 0;
    aiStack_98[0] = 2;
    aiStack_98[3] = *(int *)(unaff_EBP + 0x6c);
  }
  uStack_1c = 0;
  puVar4 = (uint *)((uint)*unaff_EDI * 0x200 + *(int *)(unaff_EBP + 0xc4) + 0x20);
  puVar3 = (uint *)((uint)unaff_EDI[1] * 0x200 + *(int *)(unaff_EBP + 200) + 0x20);
  piVar5 = (int *)0x0;
  uStack_c = param_2;
LAB_00401ab3:
  do {
    piVar1 = (int *)*puVar4;
    puVar4 = puVar4 + 1;
  } while (piVar1 < piVar5);
  if (piVar1 != piVar5) goto LAB_00401abe;
  goto LAB_00401ac9;
LAB_00401abe:
  do {
    piVar5 = (int *)*puVar3;
    puVar3 = puVar3 + 1;
  } while (piVar5 < piVar1);
  if (piVar5 == piVar1) {
LAB_00401ac9:
    iVar2 = *piVar5;
    bVar6 = false;
    if (iVar2 == 0) {
      *(uint *)(unaff_EDI + 4) = uStack_1c;
      func_0x00401bb4();
      return;
    }
    (**(code **)(iVar2 + 0xa8))();
    puVar3 = extraout_ECX;
    puVar4 = extraout_EDX;
    if (bVar6) {
      uStack_1c = uStack_1c | *(uint *)(iVar2 + 0xd8);
      if (0x4e800000 < iStack_18) {
        uStack_14 = uStack_c0;
        iStack_18 = 0x4e800000;
      }
    }
    else if (*piStack_10 != 0) {
      piStack_10 = piStack_10 + 6;
      uStack_1c = uStack_1c | *(uint *)(iVar2 + 0xd8);
    }
  }
  goto LAB_00401ab3;
}


// ==== 401BB4 ====

void rt_401BB4(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  byte bVar4;
  int iVar5;
  longlong lVar6;
  float *in_EAX;
  uint uVar7;
  uint extraout_ECX;
  uint uVar8;
  uint uVar9;
  short sVar10;
  int extraout_EDX;
  uint uVar11;
  uint *unaff_EBX;
  int *piVar12;
  int unaff_EBP;
  int unaff_ESI;
  uint *puVar13;
  uint *puVar14;
  int unaff_EDI;
  undefined4 uVar15;
  ulonglong uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  int iVar25;
  undefined4 uVar26;
  
  if (unaff_ESI == 0) {
    uVar9 = *(uint *)(unaff_EBP + 0x128);
    unaff_EBX[4] = 0;
    unaff_EBX[5] = 0;
    unaff_EBX[6] = 0;
    unaff_EBX[7] = 0;
    uVar8 = *(uint *)(unaff_EBP + 0xe8);
    uVar7 = *(uint *)(unaff_EBP + 0xec);
    uVar11 = uVar7 & 0xffff0000;
    if (uVar11 != 0) {
      unaff_EBX[7] = uVar11;
      if ((int)uVar11 < 0xfe0001) {
        uVar9 = uVar9 | 2;
      }
      uVar9 = uVar9 | 0x40;
    }
    sVar10 = (short)uVar7 << 2;
    if ((sVar10 != 0) || ((uVar8 & 0x3fffffff) != 0)) {
      uVar9 = uVar9 | 2;
    }
    *unaff_EBX = uVar9;
    unaff_EBX[2] = uVar8 << 2;
    unaff_EBX[3] = CONCAT22((short)(uVar7 >> 0x10),sVar10);
  }
  else {
    fVar22 = *(float *)(unaff_EDI + 0xc);
    fVar23 = *(float *)(unaff_EDI + 0x10);
    fVar24 = *(float *)(unaff_EDI + 0x14);
    fVar1 = *(float *)(unaff_EDI + 0x18);
    iVar25 = *(int *)(unaff_ESI + 0x110);
    iVar5 = *(int *)(unaff_EBP + 0xe4);
    unaff_EBX[6] = *(int *)(unaff_ESI + 0x10c) + *(int *)(unaff_EBP + 0xe0);
    unaff_EBX[7] = iVar25 + iVar5;
    fVar2 = *in_EAX;
    fVar3 = in_EAX[1];
    *(float *)(unaff_EDI + 0x28) = in_EAX[2] + fVar24 * fVar1;
    *(float *)(unaff_EDI + 0x24) = fVar3 + fVar23 * fVar1;
    *(float *)(unaff_EDI + 0x20) = fVar2 + fVar1 * fVar22;
    (**(code **)(unaff_ESI + 0xac))();
    *unaff_EBX = *(uint *)(unaff_EBP + 0x128) | extraout_ECX;
    bVar4 = *(byte *)(unaff_ESI + 0x18);
    unaff_EBX[2] = 0;
    unaff_EBX[3] = 0;
    if ((bVar4 & 0xc) != 0) {
      if (*(int *)(unaff_EBP + 0x7c) == 3) {
        *(byte *)unaff_EBX = (byte)*unaff_EBX & 0xf3;
      }
      else {
        uVar15 = *(undefined4 *)(unaff_EDI + 0x20);
        uVar20 = *(undefined4 *)(unaff_EDI + 0x24);
        uVar21 = *(undefined4 *)(unaff_EDI + 0x28);
        uVar26 = 0;
        iVar25 = 0x4e800000;
        if ((*(byte *)(unaff_ESI + 0x18) & 0x10) == 0) {
          fVar22 = *(float *)(unaff_EDI + 0xc);
          fVar23 = *(float *)(unaff_EDI + 0x10);
          fVar24 = *(float *)(unaff_EDI + 0x14);
        }
        else {
          fVar24 = *(float *)(unaff_EDI + 0x2c) * *(float *)(unaff_EDI + 0xc) +
                   *(float *)(unaff_EDI + 0x30) * *(float *)(unaff_EDI + 0x10) +
                   *(float *)(unaff_EDI + 0x34) * *(float *)(unaff_EDI + 0x14);
          fVar24 = fVar24 + fVar24;
          fVar22 = *(float *)(unaff_EDI + 0xc) - *(float *)(unaff_EDI + 0x2c) * fVar24;
          fVar23 = *(float *)(unaff_EDI + 0x10) - *(float *)(unaff_EDI + 0x30) * fVar24;
          fVar24 = *(float *)(unaff_EDI + 0x14) - fVar24 * *(float *)(unaff_EDI + 0x34);
        }
        for (piVar12 = *(int **)(unaff_ESI + 0x120); piVar12[1] <= iVar25; piVar12 = piVar12 + 3) {
          (**(code **)(*piVar12 + 0xa4))();
        }
        *(int *)(unaff_EBP + 0x7c) = *(int *)(unaff_EBP + 0x7c) + 1;
        rt_401BB4(uVar15,uVar20,uVar21,fVar22,fVar23,fVar24,iVar25,uVar26);
        *(int *)(unaff_EBP + 0x7c) = *(int *)(unaff_EBP + 0x7c) + -1;
      }
    }
    for (iVar25 = *(int *)(unaff_EBP + 0x78); iVar25 != 0; iVar25 = *(int *)(iVar25 + 0xcc)) {
      if ((*(uint *)(unaff_ESI + 0xc4) & *(uint *)(iVar25 + 0xa0)) == 0) {
        (**(code **)(iVar25 + 0xc0))();
        iVar25 = extraout_EDX;
      }
    }
  }
  if (*(int *)(unaff_EDI + 0x44) == 0) {
    return;
  }
  uVar8 = 0;
  uVar9 = (uint)ROUND(*(float *)(unaff_EDI + 0x18));
  uVar18 = *(undefined8 *)(unaff_EBX + 6);
  uVar19 = *(undefined8 *)(unaff_EBX + 2);
  puVar13 = (uint *)(unaff_EDI + 0x44);
  do {
    puVar14 = puVar13 + 6;
    if ((int)puVar13[1] <= (int)uVar9) {
      uVar7 = uVar9;
      if ((int)puVar13[2] < (int)uVar9) {
        uVar7 = puVar13[2];
      }
      uVar8 = uVar8 | *puVar13;
      lVar6 = (ulonglong)(uVar7 - puVar13[1]) * (ulonglong)puVar13[3];
      uVar16 = (ulonglong)((int)((ulonglong)lVar6 >> 0x20) << 0x1c | (uint)lVar6 >> 4);
      uVar17 = packssdw(uVar16,uVar16);
      uVar15 = CONCAT22((short)uVar17,(short)uVar17);
      uVar17 = psllw(*(undefined8 *)(puVar13 + 4),3);
      uVar16 = CONCAT44(uVar15,uVar15);
      uVar17 = pmulhw(uVar17,uVar16);
      uVar16 = uVar16 ^ DAT_0042a1e0;
      uVar19 = pmulhw(uVar19,uVar16);
      uVar18 = pmulhw(uVar18,uVar16);
      uVar19 = paddusw(uVar19,uVar19);
      uVar19 = paddusw(uVar19,uVar17);
      uVar18 = paddusw(uVar18,uVar18);
    }
    puVar13 = puVar14;
  } while (*puVar14 != 0);
  if (uVar8 != 0) {
    *(undefined8 *)(unaff_EBX + 2) = uVar19;
    *(undefined8 *)(unaff_EBX + 6) = uVar18;
    *unaff_EBX = *unaff_EBX | uVar8;
  }
  return;
}


// ==== 4020F1 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall rt_4020F1(int param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  uint uVar6;
  int extraout_ECX;
  uint *extraout_EDX;
  uint *extraout_EDX_00;
  uint *extraout_EDX_01;
  uint *extraout_EDX_02;
  uint *extraout_EDX_03;
  uint *extraout_EDX_04;
  uint *extraout_EDX_05;
  uint *extraout_EDX_06;
  uint *puVar7;
  uint *extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int unaff_EBP;
  uint *unaff_ESI;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  uint *puVar11;
  int unaff_EDI;
  int iVar12;
  uint uVar13;
  undefined8 *puVar14;
  ulonglong uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  ulonglong uVar19;
  short sVar20;
  short sVar21;
  short sVar22;
  uint *puVar23;
  uint *puVar24;
  
  puVar7 = (uint *)(param_1 * 0x10 + 0x188 + unaff_EBP);
  iVar12 = ((uint)((int)unaff_ESI - *(int *)(unaff_EBP + 0xc0)) >> 7) * 0x10 +
           *(int *)(unaff_EBP + 300);
  if ((*unaff_ESI & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
    rt_4019F0();
    puVar7 = extraout_EDX;
  }
  uVar6 = *puVar7;
  puVar8 = (uint *)((int)unaff_ESI + uVar6);
  *(uint *)(unaff_EBP + 0x68) = *(uint *)(iVar12 + 8) | 1;
  puVar9 = (uint *)((int)puVar8 + uVar6);
  iVar12 = iVar12 + (uVar6 >> 2);
  if ((*puVar9 & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
    rt_4019F0();
    puVar7 = extraout_EDX_00;
  }
  uVar6 = puVar7[1];
  *(uint *)(unaff_EBP + 0x68) = *(uint *)(unaff_EBP + 0x68) | *(uint *)(iVar12 + 8);
  puVar10 = (uint *)((int)puVar9 + uVar6 + uVar6);
  iVar12 = iVar12 + (uVar6 >> 2);
  puVar24 = puVar10;
  if ((*puVar10 & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
    rt_4019F0(puVar10,(int)puVar9 + uVar6);
    puVar7 = extraout_EDX_01;
  }
  uVar6 = *puVar7;
  *(uint *)(unaff_EBP + 0x68) = *(uint *)(unaff_EBP + 0x68) | *(uint *)(iVar12 + 8);
  puVar11 = (uint *)(((int)puVar10 - uVar6) - uVar6);
  puVar23 = puVar11;
  if ((*puVar11 & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
    rt_4019F0(puVar11,(int)puVar10 - uVar6);
    puVar7 = extraout_EDX_02;
  }
  *(uint *)(unaff_EBP + 0x68) = *(uint *)(unaff_EBP + 0x68) | *(uint *)((iVar12 - (uVar6 >> 2)) + 8)
  ;
  uVar6 = *puVar11;
  puVar10 = unaff_ESI;
  if (((((*unaff_ESI ^ uVar6) & 0xffffff7d) == 0) && (((*puVar9 ^ uVar6) & 0xffffff7d) == 0)) &&
     (uVar13 = uVar6 | *unaff_ESI | *puVar9 | *puVar24, ((*puVar24 ^ uVar6) & 0xffffff7d) == 0)) {
    if ((param_1 < 3) ||
       ((((((*(uint *)((int)unaff_ESI + puVar7[1]) & 0xfff00000) != *(uint *)(unaff_EBP + 0x128) ||
           (((*unaff_ESI ^ *(uint *)((int)unaff_ESI + puVar7[1])) & 0xffffff7d) == 0)) &&
          (((*puVar8 & 0xfff00000) != *(uint *)(unaff_EBP + 0x128) ||
           (((*unaff_ESI ^ *puVar8) & 0xffffff7d) == 0)))) && ((uVar13 & 0x80) == 0)) &&
        ((((*puVar8 & 0xfff00000) != *(uint *)(unaff_EBP + 0x128) || ((*puVar8 & 0x80) == 0)) &&
         (((*(uint *)((int)unaff_ESI + puVar7[1]) & 0xfff00000) != *(uint *)(unaff_EBP + 0x128) ||
          ((*(uint *)((int)unaff_ESI + puVar7[1]) & 0x80) == 0)))))))) {
      if ((uVar13 & 2) != 0) {
        uVar15 = psubsw(CONCAT44(puVar11[3],unaff_ESI[3]),CONCAT44(puVar24[3],puVar9[3]));
        uVar19 = psubsw(CONCAT44(unaff_ESI[3],puVar9[3]),CONCAT44(puVar11[3],puVar24[3]));
        uVar15 = uVar15 ^ CONCAT26(-(ushort)((longlong)uVar15 < 0),
                                   CONCAT24(-(ushort)((short)(uVar15 >> 0x20) < 0),
                                            CONCAT22(-(ushort)((short)(uVar15 >> 0x10) < 0),
                                                     -(ushort)((short)uVar15 < 0))));
        uVar19 = uVar19 ^ CONCAT26(-(ushort)((longlong)uVar19 < 0),
                                   CONCAT24(-(ushort)((short)(uVar19 >> 0x20) < 0),
                                            CONCAT22(-(ushort)((short)(uVar19 >> 0x10) < 0),
                                                     -(ushort)((short)uVar19 < 0))));
        sVar20 = (short)((ulonglong)_DAT_0042a3c4 >> 0x10);
        sVar21 = (short)((ulonglong)_DAT_0042a3c4 >> 0x20);
        sVar22 = (short)((ulonglong)_DAT_0042a3c4 >> 0x30);
        uVar15 = CONCAT26(-(ushort)(sVar22 < (short)(uVar15 >> 0x30)),
                          CONCAT24(-(ushort)(sVar21 < (short)(uVar15 >> 0x20)),
                                   CONCAT22(-(ushort)(sVar20 < (short)(uVar15 >> 0x10)),
                                            -(ushort)((short)_DAT_0042a3c4 < (short)uVar15)))) |
                 CONCAT26(-(ushort)(sVar22 < (short)(uVar19 >> 0x30)),
                          CONCAT24(-(ushort)(sVar21 < (short)(uVar19 >> 0x20)),
                                   CONCAT22(-(ushort)(sVar20 < (short)(uVar19 >> 0x10)),
                                            -(ushort)((short)_DAT_0042a3c4 < (short)uVar19))));
        uVar16 = packsswb(uVar15,uVar15);
        if ((int)uVar16 != 0) {
          if (param_1 <= *(int *)(unaff_EBP + 0x58)) goto LAB_004023c9;
          goto LAB_004024e6;
        }
        *unaff_ESI = *unaff_ESI | 2;
      }
      if ((*unaff_ESI & 0xc) != 0) {
        *(int *)(unaff_EBP + 0x5c) = *(int *)(unaff_EBP + 0x5c) + 1;
        func_0x004021af();
        *(int *)(unaff_EBP + 0x5c) = *(int *)(unaff_EBP + 0x5c) + -1;
        param_1 = extraout_ECX;
      }
      uVar6 = *unaff_ESI;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = uVar6 & 0xf;
      }
      else {
        if ((uVar6 & 2) == 0) {
          return;
        }
        uVar6 = uVar6 & 2 | 4;
      }
      (**(code **)(uVar6 * 0x10 + 0x429894 + param_1 * 4))();
      return;
    }
  }
  else if (param_1 < 3) {
    if (param_1 <= *(int *)(unaff_EBP + 0x58)) {
LAB_004023c9:
      while( true ) {
        uVar6 = *puVar10;
        uVar13 = uVar6 & 0xfffff87d;
        puVar8 = (uint *)((int)((int)puVar10 + puVar7[4]) + puVar7[5]);
        if (((uVar13 != (*(uint *)((int)puVar10 + puVar7[4]) & 0xfffff87d)) ||
            (uVar13 != (*puVar8 & 0xfffff87d))) ||
           (uVar13 != (*(uint *)((int)puVar8 - puVar7[4]) & 0xfffff87d))) break;
        puVar10 = puVar10 + 8;
        if ((uVar6 & 0xc) == 0) {
LAB_0040241a:
          for (; puVar10 != unaff_ESI; puVar10 = puVar10 + -8) {
            (**(code **)((puVar10[-8] & 0xd) * 0x10 + 0x4298b4 + param_1 * 4))();
          }
          return;
        }
      }
      (*(code *)(&DAT_00429884)[param_1])();
      goto LAB_0040241a;
    }
    iVar12 = 0;
    do {
      uVar6 = *(uint *)(iVar12 + (int)unaff_ESI);
      if (uVar6 != *(uint *)(iVar12 + (int)puVar9)) goto LAB_0040246f;
      if ((uVar6 & 0x800) != 0) goto LAB_00402491;
      iVar12 = iVar12 + 0x20;
    } while ((uVar6 & 0xc) != 0);
    func_0x00402625();
    puVar7 = extraout_EDX_03;
LAB_0040246f:
    iVar12 = 0;
    do {
      puVar10 = (uint *)(iVar12 + (int)unaff_ESI);
      if (*puVar10 != *(uint *)(iVar12 + (int)puVar23)) goto LAB_00402491;
      iVar12 = iVar12 + 0x20;
    } while ((*puVar10 & 0xc) != 0);
    func_0x00402625();
    puVar7 = extraout_EDX_04;
LAB_00402491:
    iVar12 = 0;
    do {
      uVar6 = *(uint *)(iVar12 + (int)puVar24);
      if (uVar6 != *(uint *)(iVar12 + (int)puVar9)) goto LAB_004024c3;
      if ((uVar6 & 0x800) != 0) goto LAB_004024e6;
      iVar12 = iVar12 + 0x20;
    } while ((uVar6 & 0xc) != 0);
    func_0x00402625();
    puVar7 = extraout_EDX_05;
LAB_004024c3:
    iVar12 = 0;
    do {
      puVar9 = (uint *)(iVar12 + (int)puVar24);
      if (*puVar9 != *(uint *)(iVar12 + (int)puVar23)) goto LAB_004024e6;
      iVar12 = iVar12 + 0x20;
    } while ((*puVar9 & 0xc) != 0);
    func_0x00402625();
    puVar7 = extraout_EDX_06;
  }
LAB_004024e6:
  if (param_1 == 1) {
    if ((*puVar8 & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
      rt_401907();
      puVar7 = extraout_EDX_07;
    }
    uVar6 = puVar7[1];
    if ((*(uint *)((int)puVar8 + uVar6) & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
      rt_401907();
    }
    if ((((uint *)((int)puVar8 + uVar6))[-0x20] & 0xfff00000) != *(uint *)(unaff_EBP + 0x128)) {
      rt_401907();
    }
    uVar16 = func_0x004026ab();
    puVar14 = (undefined8 *)(unaff_EDI + *(int *)(extraout_EDX_08 + 0xc));
    uVar17 = func_0x004026ab();
    uVar18 = func_0x004026ab();
    sVar20 = (short)uVar18;
    sVar21 = (short)((ulonglong)uVar18 >> 0x10);
    sVar22 = (short)((ulonglong)uVar18 >> 0x20);
    sVar1 = (short)((ulonglong)uVar18 >> 0x30);
    sVar2 = (short)uVar17;
    sVar3 = (short)((ulonglong)uVar17 >> 0x10);
    sVar4 = (short)((ulonglong)uVar17 >> 0x20);
    sVar5 = (short)((ulonglong)uVar17 >> 0x30);
    *puVar14 = CONCAT17((0 < sVar5) * (sVar5 < 0x100) * (char)((ulonglong)uVar17 >> 0x30) -
                        (0xff < sVar5),
                        CONCAT16((0 < sVar4) * (sVar4 < 0x100) * (char)((ulonglong)uVar17 >> 0x20) -
                                 (0xff < sVar4),
                                 CONCAT15((0 < sVar3) * (sVar3 < 0x100) *
                                          (char)((ulonglong)uVar17 >> 0x10) - (0xff < sVar3),
                                          CONCAT14((0 < sVar2) * (sVar2 < 0x100) * (char)uVar17 -
                                                   (0xff < sVar2),
                                                   CONCAT13((0 < sVar1) * (sVar1 < 0x100) *
                                                            (char)((ulonglong)uVar18 >> 0x30) -
                                                            (0xff < sVar1),
                                                            CONCAT12((0 < sVar22) * (sVar22 < 0x100)
                                                                     * (char)((ulonglong)uVar18 >>
                                                                             0x20) - (0xff < sVar22)
                                                                     ,CONCAT11((0 < sVar21) *
                                                                               (sVar21 < 0x100) *
                                                                               (char)((ulonglong)
                                                                                      uVar18 >> 0x10
                                                                                     ) - (0xff < 
                                                  sVar21),(0 < sVar20) * (sVar20 < 0x100) *
                                                          (char)uVar18 - (0xff < sVar20))))))));
    iVar12 = *(int *)(extraout_EDX_09 + 0xc);
    uVar17 = func_0x004026ab();
    sVar20 = (short)uVar17;
    sVar21 = (short)((ulonglong)uVar17 >> 0x10);
    sVar22 = (short)((ulonglong)uVar17 >> 0x20);
    sVar1 = (short)((ulonglong)uVar17 >> 0x30);
    sVar2 = (short)uVar16;
    sVar3 = (short)((ulonglong)uVar16 >> 0x10);
    sVar4 = (short)((ulonglong)uVar16 >> 0x20);
    sVar5 = (short)((ulonglong)uVar16 >> 0x30);
    *(ulonglong *)((int)puVar14 - iVar12) =
         CONCAT17((0 < sVar5) * (sVar5 < 0x100) * (char)((ulonglong)uVar16 >> 0x30) - (0xff < sVar5)
                  ,CONCAT16((0 < sVar4) * (sVar4 < 0x100) * (char)((ulonglong)uVar16 >> 0x20) -
                            (0xff < sVar4),
                            CONCAT15((0 < sVar3) * (sVar3 < 0x100) *
                                     (char)((ulonglong)uVar16 >> 0x10) - (0xff < sVar3),
                                     CONCAT14((0 < sVar2) * (sVar2 < 0x100) * (char)uVar16 -
                                              (0xff < sVar2),
                                              CONCAT13((0 < sVar1) * (sVar1 < 0x100) *
                                                       (char)((ulonglong)uVar17 >> 0x30) -
                                                       (0xff < sVar1),
                                                       CONCAT12((0 < sVar22) * (sVar22 < 0x100) *
                                                                (char)((ulonglong)uVar17 >> 0x20) -
                                                                (0xff < sVar22),
                                                                CONCAT11((0 < sVar21) *
                                                                         (sVar21 < 0x100) *
                                                                         (char)((ulonglong)uVar17 >>
                                                                               0x10) -
                                                                         (0xff < sVar21),
                                                                         (0 < sVar20) *
                                                                         (sVar20 < 0x100) *
                                                                         (char)uVar17 -
                                                                         (0xff < sVar20))))))));
  }
  else {
    func_0x004021af();
    func_0x004021af();
    func_0x004021af();
    func_0x004021af();
  }
  return;
}


// ==== 40A932 ====

void rt_40A932(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int unaff_EBX;
  int iVar4;
  int unaff_ESI;
  undefined4 *unaff_EDI;
  
  uVar1 = unaff_EDI[1];
  *(undefined4 *)(unaff_EBX + 0xc) = *unaff_EDI;
  *(undefined4 *)(unaff_EBX + 0x10) = uVar1;
  *(undefined4 *)(unaff_EBX + 0x14) = unaff_EDI[2];
  iVar2 = 0x18;
  iVar4 = unaff_EBX + 0x18;
  while( true ) {
    if (*(int *)(unaff_ESI + 0x168) == 0) break;
    iVar3 = (**(code **)(*(int *)(unaff_ESI + 0x168) + 0xa0))(iVar2);
    *(int *)(iVar4 + 8) = iVar3;
    iVar4 = iVar4 + iVar3;
    iVar2 = iVar3 + iVar2;
    unaff_ESI = unaff_ESI + 4;
  }
  return;
}


// ==== 40AA5B ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 __fastcall rt_40AA5B(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  float fVar2;
  undefined4 in_EAX;
  int unaff_ESI;
  undefined4 *unaff_EDI;
  bool bVar3;
  undefined1 uVar4;
  int *piStack_24;
  
  fVar2 = (float)unaff_EDI[6] - _DAT_00429a28;
  piStack_24 = (int *)(unaff_ESI + 0x168);
  iVar1 = *piStack_24;
  (**(code **)(iVar1 + 0xa4))
            (*unaff_EDI,unaff_EDI[1],unaff_EDI[2],unaff_EDI[3],unaff_EDI[4],unaff_EDI[5]);
  if (iVar1 == 0) {
    func_0x004018dd();
    do {
      do {
        piStack_24 = piStack_24 + 1;
        iVar1 = *piStack_24;
        bVar3 = false;
        if (iVar1 == 0) {
          unaff_EDI[7] = 0;
          unaff_EDI[6] = fVar2;
          return CONCAT44(param_2,in_EAX);
        }
        (**(code **)(iVar1 + 0xb0))();
      } while (bVar3);
      (**(code **)(iVar1 + 0xa4))();
      uVar4 = iVar1 != 0;
      if (iVar1 != 0) break;
      func_0x004018dd();
      (*pcRam000000b0)();
    } while ((bool)uVar4);
  }
  return CONCAT44(param_2,in_EAX);
}


