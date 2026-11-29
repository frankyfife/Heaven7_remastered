// ==== 406D55 ====

void rt_406D55(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float unaff_ESI;
  float *unaff_EDI;
  
  fVar1 = -((unaff_EDI[2] - *(float *)((int)unaff_ESI + 0x48)) * *(float *)((int)unaff_ESI + 0x14c)
            + (*unaff_EDI - *(float *)((int)unaff_ESI + 0x40)) * *(float *)((int)unaff_ESI + 0x134)
           + (unaff_EDI[1] - *(float *)((int)unaff_ESI + 0x44)) * *(float *)((int)unaff_ESI + 0x140)
           );
  fVar2 = 1.0 / (unaff_EDI[4] * *(float *)((int)unaff_ESI + 0x140) +
                 unaff_EDI[5] * *(float *)((int)unaff_ESI + 0x14c) +
                unaff_EDI[3] * *(float *)((int)unaff_ESI + 0x134));
  fVar3 = (fVar1 + *(float *)((int)unaff_ESI + 0x16c)) * fVar2;
  fVar2 = fVar2 * (fVar1 - *(float *)((int)unaff_ESI + 0x16c));
  if ((int)fVar3 < 0) {
    fVar3 = fVar2;
    if ((int)fVar2 < 0) {
      return;
    }
  }
  else if ((((uint)fVar2 & 0x80000000) == 0) && ((int)fVar2 <= (int)fVar3)) {
    fVar3 = fVar2;
  }
  if ((int)unaff_EDI[6] <= (int)fVar3) {
    return;
  }
  unaff_EDI[7] = unaff_ESI;
  unaff_EDI[6] = fVar3;
  return;
}


// ==== 406D8D ====

void rt_406D8D(void)

{
  float fVar1;
  float fVar2;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  
  fVar1 = 1.0 / (*(float *)(unaff_EDI + 0x10) * *(float *)(unaff_ESI + 0x140) +
                 *(float *)(unaff_EDI + 0x14) * *(float *)(unaff_ESI + 0x14c) +
                *(float *)(unaff_EDI + 0xc) * *(float *)(unaff_ESI + 0x134));
  fVar2 = (*(float *)(unaff_EBX + 0x10) + *(float *)(unaff_ESI + 0x16c)) * fVar1;
  fVar1 = fVar1 * (*(float *)(unaff_EBX + 0x10) - *(float *)(unaff_ESI + 0x16c));
  if ((int)fVar2 < 0) {
    fVar2 = fVar1;
    if ((int)fVar1 < 0) {
      return;
    }
  }
  else if ((((uint)fVar1 & 0x80000000) == 0) && ((int)fVar1 <= (int)fVar2)) {
    fVar2 = fVar1;
  }
  if (*(int *)(unaff_EDI + 0x18) <= (int)fVar2) {
    return;
  }
  *(int *)(unaff_EDI + 0x1c) = unaff_ESI;
  *(float *)(unaff_EDI + 0x18) = fVar2;
  return;
}


// ==== 406E96 ====

void rt_406E96(void)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar7;
  float10 fVar8;
  float10 extraout_ST1;
  
  fVar7 = (float10)*(float *)(unaff_EDI + 0x20);
  fVar8 = (float10)func_0x0040182d();
  uVar3 = *(uint *)(unaff_ESI + 0x2c);
  uVar6 = (uint)(float)((float10)*(float *)(unaff_ESI + 0xf8) * extraout_ST1) & 0x80000000;
  uVar4 = *(uint *)(unaff_ESI + 0x30);
  *(uint *)(unaff_EDI + 0x2c) = uVar6 ^ *(uint *)(unaff_ESI + 0x28);
  *(uint *)(unaff_EDI + 0x30) = uVar3 ^ uVar6;
  *(uint *)(unaff_EDI + 0x34) = uVar4 ^ uVar6;
  uVar3 = *(uint *)(unaff_ESI + 0x18);
  if ((uVar3 & 0x801) != 0) {
    *(undefined4 *)(unaff_EBX + 4) = *(undefined4 *)(unaff_ESI + 0x160);
    fVar1 = *(float *)(unaff_ESI + 0xe4);
    fVar2 = *(float *)(unaff_ESI + 0xec);
    *(int *)(unaff_EBX + 0x10) =
         (int)ROUND(fVar7 * (float10)*(float *)(unaff_ESI + 0xe0) +
                    (float10)*(float *)(unaff_ESI + 0xe8));
    *(int *)(unaff_EBX + 0x14) = (int)ROUND(fVar8 * (float10)fVar1 + (float10)fVar2);
    if ((uVar3 & 0x800) != 0) {
      rt_40A0E7();
    }
    return;
  }
  uVar5 = *(undefined4 *)(unaff_ESI + 0xf4);
  *(undefined4 *)(unaff_EBX + 0x10) = *(undefined4 *)(unaff_ESI + 0xf0);
  *(undefined4 *)(unaff_EBX + 0x14) = uVar5;
  return;
}


// ==== 4072E3 ====

void rt_4072E3(void)

{
  float fVar1;
  float fVar2;
  float unaff_ESI;
  float *unaff_EDI;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  float10 fVar6;
  float10 extraout_ST1;
  float10 extraout_ST1_00;
  float10 fVar7;
  
  fVar3 = (float10)*unaff_EDI;
  fVar4 = (float10)func_0x0040182d();
  fVar1 = *(float *)((int)unaff_ESI + 0x178);
  fVar5 = (float10)unaff_EDI[4];
  fVar6 = (float10)func_0x0040183a();
  fVar7 = fVar6 * fVar6 + fVar5 * fVar5;
  fVar5 = fVar5 * (float10)(float)fVar3 + fVar6 * (float10)(float)fVar4;
  fVar3 = fVar5 * fVar5 - fVar7 * (float10)(float)((fVar4 * fVar4 + fVar3 * fVar3) - (float10)fVar1)
  ;
  if (((uint)(float)fVar3 & 0x80000000) == 0) {
    fVar3 = (SQRT(fVar3) * (float10)*(float *)((int)unaff_ESI + 0xf8) + fVar5) / -fVar7;
    fVar1 = (float)fVar3;
    if ((((-1 < (int)fVar1) && ((int)fVar1 < (int)unaff_EDI[6])) &&
        (fVar2 = (float)(fVar3 * (float10)(float)extraout_ST1_00 + (float10)(float)extraout_ST1),
        -1 < (int)fVar2)) && ((int)fVar2 < *(int *)((int)unaff_ESI + 0x16c))) {
      unaff_EDI[7] = unaff_ESI;
      unaff_EDI[6] = fVar1;
      return;
    }
  }
  return;
}


// ==== 4074B1 ====

void rt_4074B1(void)

{
  float fVar1;
  float fVar2;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar3;
  float10 fVar4;
  float10 extraout_ST1;
  float10 fVar5;
  
  fVar3 = (float10)*(float *)(unaff_EDI + 0x10);
  fVar4 = (float10)func_0x0040183a();
  fVar5 = fVar4 * fVar4 + fVar3 * fVar3;
  fVar4 = fVar3 * (float10)*(float *)(unaff_EBX + 0x14) +
          fVar4 * (float10)*(float *)(unaff_EBX + 0x10);
  fVar3 = fVar4 * fVar4 - fVar5 * (float10)*(float *)(unaff_EBX + 0xc);
  if (((uint)(float)fVar3 & 0x80000000) == 0) {
    fVar3 = (SQRT(fVar3) * (float10)*(float *)(unaff_ESI + 0xf8) + fVar4) / -fVar5;
    fVar1 = (float)fVar3;
    if ((((-1 < (int)fVar1) && ((int)fVar1 < *(int *)(unaff_EDI + 0x18))) &&
        (fVar2 = (float)(fVar3 * (float10)(float)extraout_ST1 +
                        (float10)*(float *)(unaff_EBX + 0x18)), -1 < (int)fVar2)) &&
       ((int)fVar2 < *(int *)(unaff_ESI + 0x16c))) {
      *(int *)(unaff_EDI + 0x1c) = unaff_ESI;
      *(float *)(unaff_EDI + 0x18) = fVar1;
      return;
    }
  }
  return;
}


// ==== 4073AF ====

void rt_4073AF(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float unaff_ESI;
  float *unaff_EDI;
  
  fVar4 = *unaff_EDI - *(float *)((int)unaff_ESI + 0x40);
  fVar3 = unaff_EDI[2] - *(float *)((int)unaff_ESI + 0x48);
  fVar1 = unaff_EDI[3];
  fVar2 = unaff_EDI[5];
  fVar5 = fVar2 * fVar2 + fVar1 * fVar1;
  fVar1 = fVar1 * fVar4 + fVar2 * fVar3;
  fVar2 = fVar1 * fVar1 -
          fVar5 * ((fVar3 * fVar3 + fVar4 * fVar4) - *(float *)((int)unaff_ESI + 0x178));
  if (((uint)fVar2 & 0x80000000) == 0) {
    fVar1 = (SQRT(fVar2) * *(float *)((int)unaff_ESI + 0xf8) + fVar1) / -fVar5;
    if ((((-1 < (int)fVar1) && ((int)fVar1 < (int)unaff_EDI[6])) &&
        (fVar2 = fVar1 * unaff_EDI[4] + (unaff_EDI[1] - *(float *)((int)unaff_ESI + 0x44)),
        -1 < (int)fVar2)) && ((int)fVar2 < *(int *)((int)unaff_ESI + 0x16c))) {
      unaff_EDI[7] = unaff_ESI;
      unaff_EDI[6] = fVar1;
      return;
    }
  }
  return;
}


// ==== 40754A ====

void rt_40754A(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  
  fVar1 = *(float *)(unaff_EDI + 0xc);
  fVar2 = *(float *)(unaff_EDI + 0x14);
  fVar3 = fVar2 * fVar2 + fVar1 * fVar1;
  fVar1 = fVar1 * *(float *)(unaff_EBX + 0x14) + fVar2 * *(float *)(unaff_EBX + 0x10);
  fVar2 = fVar1 * fVar1 - fVar3 * *(float *)(unaff_EBX + 0xc);
  if (((uint)fVar2 & 0x80000000) == 0) {
    fVar1 = (SQRT(fVar2) * *(float *)(unaff_ESI + 0xf8) + fVar1) / -fVar3;
    if ((((-1 < (int)fVar1) && ((int)fVar1 < *(int *)(unaff_EDI + 0x18))) &&
        (fVar2 = fVar1 * *(float *)(unaff_EDI + 0x10) + *(float *)(unaff_EBX + 0x18),
        -1 < (int)fVar2)) && ((int)fVar2 < *(int *)(unaff_ESI + 0x16c))) {
      *(int *)(unaff_EDI + 0x1c) = unaff_ESI;
      *(float *)(unaff_EDI + 0x18) = fVar1;
      return;
    }
  }
  return;
}


// ==== 407AF7 ====

void rt_407AF7(void)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  int unaff_EBX;
  int unaff_ESI;
  int unaff_EDI;
  float10 fVar4;
  float10 extraout_ST1;
  float10 fVar5;
  
  fVar1 = *(float *)(unaff_ESI + 0x40);
  uVar3 = *(undefined4 *)(unaff_ESI + 0x160);
  fVar4 = (float10)*(float *)(unaff_ESI + 0x168);
  fVar5 = fVar4 * ((float10)*(float *)(unaff_EDI + 0x24) - (float10)*(float *)(unaff_ESI + 0x44));
  *(float *)(unaff_EDI + 0x34) =
       (float)(((float10)*(float *)(unaff_EDI + 0x28) - (float10)*(float *)(unaff_ESI + 0x48)) *
              fVar4);
  *(float *)(unaff_EDI + 0x30) = (float)fVar5;
  *(float *)(unaff_EDI + 0x2c) =
       (float)(((float10)*(float *)(unaff_EDI + 0x20) - (float10)fVar1) * fVar4);
  *(undefined4 *)(unaff_EBX + 4) = uVar3;
  func_0x00401899();
  fVar1 = *(float *)(unaff_ESI + 0xe4);
  fVar2 = *(float *)(unaff_ESI + 0xec);
  *(int *)(unaff_EBX + 0x10) =
       (int)ROUND(extraout_ST1 * (float10)*(float *)(unaff_ESI + 0xe0) +
                  (float10)*(float *)(unaff_ESI + 0xe8));
  *(int *)(unaff_EBX + 0x14) = (int)ROUND(fVar5 * (float10)fVar1 + (float10)fVar2);
  return;
}


// ==== 407B6E ====

void rt_407B6E(void)

{
  float fVar1;
  float fVar2;
  int unaff_EBX;
  undefined4 unaff_ESI;
  int unaff_EDI;
  
  fVar1 = *(float *)(unaff_EBX + 0x14) * *(float *)(unaff_EDI + 0x14) +
          *(float *)(unaff_EBX + 0x10) * *(float *)(unaff_EDI + 0x10) +
          *(float *)(unaff_EBX + 0xc) * *(float *)(unaff_EDI + 0xc);
  fVar2 = fVar1 * fVar1 - *(float *)(unaff_EBX + 0x18);
  if (((((uint)fVar2 & 0x80000000) == 0) && (fVar1 = SQRT(fVar2) + fVar1, -1 < (int)fVar1)) &&
     ((int)fVar1 < *(int *)(unaff_EDI + 0x18))) {
    *(float *)(unaff_EDI + 0x18) = fVar1;
    *(undefined4 *)(unaff_EDI + 0x1c) = unaff_ESI;
    return;
  }
  return;
}


