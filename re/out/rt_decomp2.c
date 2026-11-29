// ==== 40A0E7 ====

void __fastcall rt_40A0E7(float *param_1,float *param_2)

{
  undefined4 uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  int unaff_EBX;
  uint uVar7;
  int unaff_ESI;
  int unaff_EDI;
  
  iVar6 = (*(uint *)(unaff_EBX + 0x10) >> 5 & 0x3fc00) +
          *(int *)(*(int *)(unaff_ESI + 0x100) + 0x24);
  uVar7 = *(uint *)(unaff_EBX + 0x14) >> 0xd & 0x3fc;
  fVar5 = *(float *)(unaff_ESI + 0x15c) * (float)*(short *)(iVar6 + 2 + uVar7);
  fVar2 = *(float *)(unaff_ESI + 0x15c) * (float)*(short *)(iVar6 + uVar7);
  fVar3 = *param_1 * fVar2 + *param_2 * fVar5 + *(float *)(unaff_EDI + 0x2c);
  fVar4 = param_1[1] * fVar2 + param_2[1] * fVar5 + *(float *)(unaff_EDI + 0x30);
  fVar2 = param_1[2] * fVar2 + param_2[2] * fVar5 + *(float *)(unaff_EDI + 0x34);
  fVar5 = 1.0 / SQRT(fVar3 * fVar3 + fVar4 * fVar4 + fVar2 * fVar2);
  *(float *)(unaff_EDI + 0x34) = fVar2 * fVar5;
  *(float *)(unaff_EDI + 0x2c) = fVar3 * fVar5;
  *(float *)(unaff_EDI + 0x30) = fVar5 * fVar4;
  if ((*(uint *)(unaff_ESI + 0x18) & 1) == 0) {
    uVar1 = *(undefined4 *)(unaff_ESI + 0xf4);
    *(undefined4 *)(unaff_EBX + 0x10) = *(undefined4 *)(unaff_ESI + 0xf0);
    *(undefined4 *)(unaff_EBX + 0x14) = uVar1;
  }
  return;
}


// ==== 40D0F4 ====

void rt_40D0F4(void)

{
  float fVar1;
  float *in_EAX;
  
  fVar1 = SQRT(*in_EAX * *in_EAX + in_EAX[1] * in_EAX[1] + in_EAX[2] * in_EAX[2]);
  if (ABS(fVar1) != 0.0) {
    fVar1 = 1.0 / fVar1;
    *in_EAX = *in_EAX * fVar1;
    in_EAX[1] = in_EAX[1] * fVar1;
    in_EAX[2] = in_EAX[2] * fVar1;
    return;
  }
  return;
}


