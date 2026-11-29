// ===== FUN_00401131 @ 00401131 size 388

/* WARNING: Removing unreachable block (ram,0x00401148) */

byte * FUN_00401131(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte *in_EAX;
  uint uVar4;
  HMODULE hInstance;
  byte *pbVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  int iVar7;
  undefined4 uVar8;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int unaff_EBP;
  byte in_CF;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_IF;
  byte in_OF;
  byte in_NT;
  byte in_AC;
  byte in_VIF;
  byte in_VIP;
  byte in_ID;
  uint uVar9;
  undefined8 uVar10;
  ulonglong uVar11;
  undefined4 uVar6;
  
  uVar9 = (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
          (uint)(in_TF & 1) * 0x100 | (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 |
          (uint)(in_AF & 1) * 0x10 | (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1) |
          (uint)(in_ID & 1) * 0x200000 | (uint)(in_VIP & 1) * 0x100000 |
          (uint)(in_VIF & 1) * 0x80000 | (uint)(in_AC & 1) * 0x40000;
  uVar4 = uVar9 ^ 0x200000;
  if (((uint)((uVar4 & 0x4000) != 0) * 0x4000 | (uint)((uVar4 & 0x800) != 0) * 0x800 |
       (uint)((uVar4 & 0x200) != 0) * 0x200 | (uint)((uVar4 & 0x100) != 0) * 0x100 |
       (uint)((uVar4 & 0x80) != 0) * 0x80 | (uint)((uVar4 & 0x40) != 0) * 0x40 |
       (uint)((uVar4 & 0x10) != 0) * 0x10 | (uint)((uVar4 & 4) != 0) * 4 | (uint)((uVar4 & 1) != 0)
       | (uint)((uVar4 & 0x200000) != 0) * 0x200000 | (uint)((uVar4 & 0x40000) != 0) * 0x40000) !=
      uVar9) {
    iVar7 = cpuid_Version_info(1);
    if ((*(uint *)(iVar7 + 8) & 0x800000) != 0) {
      FUN_004099bd(*(undefined4 *)(iVar7 + 0xc),*(uint *)(iVar7 + 8));
      iVar7 = 0;
      *(undefined4 *)(unaff_EBP + 0x150) = 1;
      while( true ) {
        pbVar5 = in_EAX + 1;
        bVar1 = *in_EAX;
        if (bVar1 < 0x20) break;
        in_EAX = pbVar5;
        if (bVar1 != 0x20) {
          iVar7 = iVar7 + 1;
          if (bVar1 == 0x6e) {
            *(undefined1 *)(unaff_EBP + 0x14) = 1;
          }
          if (bVar1 == 0x61) {
            *(undefined1 *)(unaff_EBP + 0x58) = 2;
          }
          if (bVar1 == 0x6c) {
            *(undefined1 *)(unaff_EBP + 0x1c) = 1;
          }
          if (bVar1 == 0x62) {
            *(undefined1 *)(unaff_EBP + 0x58) = 1;
          }
          if (bVar1 == 0x74) {
            *(undefined1 *)(unaff_EBP + 0x18) = 1;
          }
          if (bVar1 == 0x77) {
            *(undefined1 *)(unaff_EBP + 0x150) = 0;
          }
          if (bVar1 == 100) {
            *(undefined1 *)(unaff_EBP + 0x154) = 1;
          }
          if (bVar1 == 0x73) {
            *(undefined1 *)(unaff_EBP + 0x15) = 1;
          }
          cVar3 = bVar1 - 0x30;
          if ((-1 < cVar3) && (cVar3 < '\x04')) {
            *(char *)(unaff_EBP + 0x10) = cVar3;
          }
        }
      }
      if (iVar7 == 0) {
        hInstance = GetModuleHandleA((LPCSTR)0x0);
        pbVar5 = (byte *)DialogBoxIndirectParamA
                                   (hInstance,(LPCDLGTEMPLATEA)&DAT_00410088,(HWND)0x0,
                                    (DLGPROC)&LAB_00401000,(LPARAM)hInstance);
        if ((char)pbVar5 == '\0') {
          return pbVar5;
        }
      }
      iVar7 = *(int *)(unaff_EBP + 0x10);
      uVar2 = *(ushort *)(&DAT_00410029 + iVar7 * 4);
      *(uint *)(unaff_EBP + 0x138) = (uint)*(ushort *)(&DAT_00410027 + iVar7 * 4);
      *(uint *)(unaff_EBP + 0x13c) = (uint)uVar2;
      uVar10 = FUN_0040c4eb(iVar7,(uint)uVar2);
      pbVar5 = (byte *)uVar10;
      if (pbVar5 == (byte *)0x0) {
        uVar10 = FUN_00401800(extraout_ECX,(int)((ulonglong)uVar10 >> 0x20));
        uVar10 = FUN_00408fff(extraout_ECX_00,(int)((ulonglong)uVar10 >> 0x20));
        uVar10 = FUN_00409a0c(extraout_ECX_01,(int)((ulonglong)uVar10 >> 0x20));
        uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
        uVar6 = extraout_ECX_02;
        if ((-1 < (int)uVar10) && ((char)uVar10 != '\x1b')) {
          FUN_0040b84d(extraout_ECX_02,uVar8);
          do {
            FUN_0040bee1();
            uVar6 = extraout_ECX_03;
            uVar8 = extraout_EDX;
            iVar7 = unaff_EBP;
            do {
              do {
                uVar10 = FUN_004016cc(uVar6,uVar8);
                uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
                uVar6 = extraout_ECX_04;
                if (((int)uVar10 < 0) || ((char)uVar10 == '\x1b')) goto LAB_004012aa;
                unaff_EBP = iVar7;
                if ((char)uVar10 == ' ') {
                  FUN_0040c4e4();
                  *(undefined4 *)(iVar7 + 0x58) = 0;
                  *(undefined4 *)(iVar7 + 0x50) = 0;
                  *(undefined4 *)(iVar7 + 0x5c) = 0;
                  *(byte *)(unaff_EBP + 0x54) = *(byte *)(unaff_EBP + 0x54) ^ 1;
                  uVar6 = extraout_ECX_05;
                  uVar8 = extraout_EDX_00;
                }
                uVar11 = FUN_0040b80c(uVar6,uVar8);
                uVar8 = (undefined4)(uVar11 >> 0x20);
                uVar6 = extraout_ECX_06;
                iVar7 = unaff_EBP;
              } while ((int)uVar11 < 0);
              uVar10 = FUN_00409a50(0x1234dc,(int)((((uVar11 & 0xffffffff) >> 0x15) << 0x20 |
                                                   (uVar11 & 0xffffffff) * 0x800 & 0xffffffff) %
                                                  0x1234dc));
              uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
              uVar6 = extraout_ECX_07;
            } while ((int)uVar10 != 0);
          } while ((*(byte *)(unaff_EBP + 0x1c) & 1) != 0);
LAB_004012aa:
          uVar10 = FUN_0040bf64(uVar6,uVar8);
          uVar8 = (undefined4)((ulonglong)uVar10 >> 0x20);
          uVar6 = extraout_ECX_08;
        }
        uVar10 = FUN_0040c506(uVar6,uVar8);
        pbVar5 = (byte *)uVar10;
      }
      return pbVar5;
    }
  }
  FUN_004017d3();
  return in_EAX;
}


// ===== FUN_004012b8 @ 004012b8 size 546

char * FUN_004012b8(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  int *unaff_EBP;
  undefined1 *puVar5;
  DWORD dwStyle;
  uint X;
  uint Y;
  int *piVar6;
  HWND hWndParent;
  int iVar7;
  HMENU hMenu;
  HMODULE pHVar8;
  LPVOID lpParam;
  undefined1 auStack_2e4 [56];
  int iStack_2ac;
  undefined4 uStack_298;
  undefined4 uStack_288;
  undefined4 uStack_4c;
  int *piStack_48;
  int *piStack_44;
  HWND pHStack_40;
  int *piStack_3c;
  undefined4 uStack_38;
  int *piStack_34;
  undefined4 uStack_30;
  
  puVar5 = auStack_2e4;
  for (iVar3 = 0x2e4; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  iVar3 = DirectDrawCreate();
  if (iVar3 == 0) {
    DAT_00429868 = GetModuleHandleA((LPCSTR)0x0);
    RegisterClassA((WNDCLASSA *)&DAT_00429858);
    lpParam = (LPVOID)0x0;
    hMenu = (HMENU)0x0;
    hWndParent = (HWND)0x0;
    pHVar8 = DAT_00429868;
    if ((*(byte *)(unaff_EBP + 6) & 1) == 0) {
      iVar3 = GetSystemMetrics(0);
      unaff_EBP[2] = iVar3;
      iVar3 = GetSystemMetrics(1);
      unaff_EBP[3] = iVar3;
      piVar1 = unaff_EBP + 4;
      SystemParametersInfoA(5,0,piVar1,0);
      *piVar1 = *piVar1 + 4;
      iVar3 = GetSystemMetrics(4);
      unaff_EBP[5] = iVar3;
      iVar3 = *piVar1 * 2 + unaff_EBP[5] + unaff_EBP[1];
      iVar2 = *piVar1 * 2 + *unaff_EBP;
      if ((*(byte *)(unaff_EBP + 7) & 1) != 0) {
        iVar3 = iVar3 + unaff_EBP[1];
        iVar2 = iVar2 + *unaff_EBP;
      }
      Y = (uint)-(iVar3 - unaff_EBP[3]) >> 1;
      X = (uint)-(iVar2 - unaff_EBP[2]) >> 1;
      dwStyle = 0xcf0000;
    }
    else {
      iVar3 = unaff_EBP[1];
      iVar2 = *unaff_EBP;
      Y = 0;
      X = 0;
      dwStyle = 0x80000000;
    }
    DAT_00429854 = CreateWindowExA(0,PTR_DAT_0042987c,s_Heaven_7_00410000,dwStyle,X,Y,iVar2,iVar3,
                                   hWndParent,hMenu,pHVar8,lpParam);
    ShowWindow(DAT_00429854,1);
    piVar1 = (int *)unaff_EBP[8];
    iVar3 = *piVar1;
    if ((*(byte *)(unaff_EBP + 6) & 1) == 0) {
      (**(code **)(iVar3 + 0x50))();
    }
    else {
      SetCursor((HCURSOR)0x0);
      (**(code **)(iVar3 + 0x50))();
      bVar4 = 0x20;
      do {
        iVar2 = (**(code **)(iVar3 + 0x54))(piVar1);
        if (iVar2 == 0) goto LAB_00401402;
        bVar4 = bVar4 - 8;
      } while (8 < bVar4);
      (**(code **)(iVar3 + 0x54))();
    }
LAB_00401402:
    uStack_288 = 0x200;
    piVar6 = unaff_EBP + 10;
    iVar7 = 0;
    iVar2 = (**(code **)(iVar3 + 0x18))();
    if (iVar2 == 0) {
      FUN_00401531();
      (**(code **)(*(int *)unaff_EBP[10] + 0x58))((int *)unaff_EBP[10],&stack0xfffffd00);
      if (iStack_2ac != 8) {
        FUN_0040c76e();
        uStack_298 = 0x40;
        LOCK();
        UNLOCK();
        unaff_EBP[2] = iVar7;
        LOCK();
        UNLOCK();
        unaff_EBP[3] = (int)piVar6;
        iVar2 = (**(code **)(iVar3 + 0x18))(piVar1,&stack0xfffffd00,unaff_EBP + 9,0);
        if (iVar2 == 0) {
          if ((*(byte *)(unaff_EBP + 6) & 1) != 0) {
            return (char *)0x0;
          }
          piStack_34 = unaff_EBP + 0xb;
          uStack_30 = 0;
          uStack_38 = 0;
          pHStack_40 = (HWND)0x4014b0;
          piStack_3c = piVar1;
          iVar3 = (**(code **)(iVar3 + 0x10))();
          if (iVar3 == 0) {
            piStack_48 = (int *)unaff_EBP[0xb];
            pHStack_40 = DAT_00429854;
            piStack_44 = (int *)0x0;
            uStack_4c = 0x4014c5;
            iVar3 = (**(code **)(*piStack_48 + 0x20))();
            if (iVar3 == 0) {
              piStack_44 = (int *)unaff_EBP[10];
              pHStack_40 = (HWND)unaff_EBP[0xb];
              piStack_48 = (int *)0x4014d5;
              iVar3 = (**(code **)(*piStack_44 + 0x70))();
              if (iVar3 == 0) {
                return (char *)0x0;
              }
            }
          }
          (**(code **)(*(int *)unaff_EBP[9] + 8))((int *)unaff_EBP[9]);
        }
        (**(code **)(*(int *)unaff_EBP[10] + 8))((int *)unaff_EBP[10]);
      }
    }
    if ((*(byte *)(unaff_EBP + 6) & 1) != 0) {
      (**(code **)(*(int *)unaff_EBP[8] + 0x4c))((int *)unaff_EBP[8]);
    }
    DestroyWindow(DAT_00429854);
    (**(code **)(*(int *)unaff_EBP[8] + 8))((int *)unaff_EBP[8]);
  }
  return s_DDraw_error__0042982c;
}


// ===== FUN_004014da @ 004014da size 87

char * FUN_004014da(void)

{
  int *piVar1;
  int unaff_EBP;
  
  LOCK();
  piVar1 = *(int **)(unaff_EBP + 0x2c);
  *(int *)(unaff_EBP + 0x2c) = 0;
  UNLOCK();
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1);
  }
  (**(code **)(**(int **)(unaff_EBP + 0x24) + 8))(*(int **)(unaff_EBP + 0x24));
  (**(code **)(**(int **)(unaff_EBP + 0x28) + 8))(*(int **)(unaff_EBP + 0x28));
  if ((*(byte *)(unaff_EBP + 0x18) & 1) != 0) {
    (**(code **)(**(int **)(unaff_EBP + 0x20) + 0x4c))(*(int **)(unaff_EBP + 0x20));
  }
  DestroyWindow(DAT_00429854);
  (**(code **)(**(int **)(unaff_EBP + 0x20) + 8))(*(int **)(unaff_EBP + 0x20));
  return s_DDraw_error__0042982c;
}


// ===== FUN_00401531 @ 00401531 size 52

void FUN_00401531(void)

{
  int unaff_EBP;
  undefined4 local_64 [20];
  undefined4 local_14;
  
  if ((*(byte *)(unaff_EBP + 0x18) & 1) != 0) {
    local_64[0] = 100;
    local_14 = 0;
    (**(code **)(**(int **)(unaff_EBP + 0x28) + 0x14))
              (*(int **)(unaff_EBP + 0x28),0,0,0,0x1000400,local_64);
  }
  return;
}


// ===== entry @ 0040168c size 61

void entry(void)

{
  byte *pbVar1;
  byte *pbVar2;
  UINT unaff_retaddr;
  
  pbVar1 = (byte *)GetCommandLineA();
  if (*pbVar1 == 0x22) {
    do {
      pbVar2 = pbVar1;
      pbVar1 = pbVar2 + 1;
      if (*pbVar1 == 0) goto LAB_004016bd;
    } while (*pbVar1 != 0x22);
    pbVar1 = pbVar2 + 2;
LAB_004016b0:
    for (; (*pbVar1 != 0 && (*pbVar1 < 0x21)); pbVar1 = pbVar1 + 1) {
    }
  }
  else {
    for (; *pbVar1 != 0; pbVar1 = pbVar1 + 1) {
      if (*pbVar1 < 0x21) goto LAB_004016b0;
    }
  }
LAB_004016bd:
  FUN_00401131();
                    /* WARNING: Could not recover jumptable at 0x004016c3. Too many branches */
                    /* WARNING: Subroutine does not return */
                    /* WARNING: Treating indirect jump as call */
  ExitProcess(unaff_retaddr);
  return;
}


// ===== FUN_004016cc @ 004016cc size 99

undefined8 __fastcall FUN_004016cc(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  BOOL BVar2;
  tagMSG tStack_3c;
  uint local_4;
  
  local_4 = 0;
  while (BVar2 = PeekMessageA(&tStack_3c,(HWND)0x0,0,0,1), BVar2 != 0) {
    uVar1 = tStack_3c.wParam;
    if (tStack_3c.message != 0x100) {
      if (tStack_3c.message == 0x104) {
        uVar1 = tStack_3c.wParam | 0x10000;
      }
      else {
        uVar1 = local_4;
        if (tStack_3c.message == 0x12) goto LAB_00401723;
      }
    }
    local_4 = uVar1;
    DispatchMessageA(&tStack_3c);
  }
  if (DAT_00429880 == '\x01') {
LAB_00401723:
    local_4 = 0xffffffff;
  }
  return CONCAT44(param_2,local_4);
}


// ===== FUN_00401778 @ 00401778 size 48

undefined8 __fastcall FUN_00401778(undefined4 param_1,undefined4 param_2)

{
  SIZE_T in_EAX;
  undefined1 *puVar1;
  UINT uExitCode;
  undefined1 *puVar2;
  
  puVar1 = GlobalAlloc(0,in_EAX);
  puVar2 = puVar1;
  if (puVar1 == (undefined1 *)0x0) {
    uExitCode = FUN_004017d3();
                    /* WARNING: Subroutine does not return */
    ExitProcess(uExitCode);
  }
  for (; in_EAX != 0; in_EAX = in_EAX - 1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  return CONCAT44(param_2,puVar1);
}


// ===== FUN_004017a9 @ 004017a9 size 20

undefined8 __fastcall FUN_004017a9(undefined4 param_1,undefined4 param_2)

{
  HGLOBAL in_EAX;
  
  if (in_EAX != (HGLOBAL)0x0) {
    GlobalFree(in_EAX);
  }
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_004017d3 @ 004017d3 size 22

undefined4 FUN_004017d3(void)

{
  LPCSTR in_EAX;
  
  MessageBoxA((HWND)0x0,in_EAX,s_Heaven_7_00410000,0x10);
  return 0xffffffff;
}


// ===== FUN_004017e9 @ 004017e9 size 20

undefined8 __fastcall FUN_004017e9(undefined4 param_1,undefined4 param_2)

{
  DWORD DVar1;
  
  DVar1 = timeGetTime();
  return CONCAT44(param_2,DVar1 * 0x4a9);
}


// ===== FUN_00401800 @ 00401800 size 45

undefined8 __fastcall FUN_00401800(undefined4 param_1,undefined4 param_2)

{
  undefined4 in_EAX;
  int iVar1;
  int unaff_EBP;
  
  FUN_00406954();
  *(undefined4 *)(unaff_EBP + 0x40) = 1;
  if (DAT_00429884 == 0) {
    iVar1 = 0x90;
    do {
      *(int *)(&DAT_00429880 + iVar1) = *(int *)(&DAT_00429880 + iVar1) + 0x40182c;
      iVar1 = iVar1 + -4;
    } while (iVar1 != 0);
  }
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_00406954 @ 00406954 size 7

void FUN_00406954(void)

{
  return;
}


// ===== FUN_00407d70 @ 00407d70 size 20

void __fastcall FUN_00407d70(undefined4 param_1,int param_2)

{
  int in_EAX;
  int iVar1;
  int unaff_EBX;
  int unaff_EDI;
  float10 in_ST0;
  
  iVar1 = *(int *)(param_2 + 4);
  do {
    *(float *)(unaff_EDI + iVar1 * 4) =
         (float)(((float10)*(float *)(in_EAX + iVar1 * 4) -
                 (float10)*(float *)(unaff_EBX + iVar1 * 4)) * in_ST0);
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}


// ===== FUN_00407d84 @ 00407d84 size 129

undefined8 __fastcall FUN_00407d84(undefined4 param_1,int param_2)

{
  undefined4 in_EAX;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int extraout_EDX;
  int extraout_EDX_00;
  
  FUN_00407d70(param_1,param_2);
  FUN_00407d70(extraout_ECX,extraout_EDX);
  FUN_00407d70(extraout_ECX_00,extraout_EDX_00);
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_00407e05 @ 00407e05 size 424

undefined8 __fastcall FUN_00407e05(undefined4 param_1,float param_2)

{
  float *pfVar1;
  float *pfVar2;
  float *pfVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  undefined4 in_EAX;
  float *pfVar8;
  int extraout_ECX;
  int iVar9;
  float extraout_EDX;
  float fVar10;
  int unaff_EBX;
  int iVar11;
  int *piVar12;
  int *piVar13;
  undefined4 *puVar14;
  undefined8 uVar15;
  float afStack_74 [8];
  float afStack_54 [8];
  float fStack_34;
  float local_30;
  float local_2c;
  float fStack_28;
  float fStack_24;
  
  piVar13 = *(int **)((int)param_2 + 0x24);
  if (unaff_EBX < 1) {
    unaff_EBX = 1;
  }
  if ((int)*(uint *)((int)param_2 + 0x1c) <= unaff_EBX) {
    unaff_EBX = (int)((ulonglong)(longlong)unaff_EBX % (ulonglong)*(uint *)((int)param_2 + 0x1c));
    fStack_34 = param_2;
  }
  fStack_24 = param_2;
  if ((piVar13 != (int *)0x0) && (fVar10 = param_2, *piVar13 < unaff_EBX)) goto LAB_00407eb8;
  fVar10 = param_2;
  piVar13 = *(int **)((int)param_2 + 0x20);
  do {
    do {
      piVar12 = piVar13;
      fStack_34 = 5.922749e-39;
      (**(code **)((int)fVar10 + 0x14))();
      piVar13 = piVar12 + 0x10;
      *(int **)((int)extraout_EDX + 0x24) = piVar13;
      fVar10 = extraout_EDX;
    } while (piVar12[0x20] <= unaff_EBX);
    if (*(int *)((int)extraout_EDX + 4) != 0) {
      fStack_34 = 3.0;
      uVar15 = FUN_00407d84(1,(int)extraout_EDX);
      uVar15 = FUN_00407d84(extraout_ECX + -1,(int)((ulonglong)uVar15 >> 0x20));
      fVar10 = (float)((ulonglong)uVar15 >> 0x20);
      piVar13 = piVar12 + 0x10;
      iVar9 = *(int *)((int)fVar10 + 4) * 2;
      puVar14 = (undefined4 *)((int)fVar10 + 0x68 + *(int *)((int)fVar10 + 4) * 0x10);
      do {
        fVar6 = *(float *)((int)piVar12 + iVar9 * 2 + 0x80) - *(float *)((int)piVar13 + iVar9 * 2);
        fVar4 = *(float *)((int)afStack_74 + iVar9 * 2);
        fVar5 = *(float *)((int)afStack_54 + iVar9 * 2);
        puVar14[-4] = *(undefined4 *)((int)piVar13 + iVar9 * 2);
        puVar14[-3] = *(undefined4 *)((int)afStack_74 + iVar9 * 2);
        puVar14[-2] = (fVar6 * fStack_34 - (fVar4 + fVar4)) - fVar5;
        puVar14[-1] = fVar5 + (fVar4 - (fVar6 + fVar6));
        iVar9 = iVar9 + -2;
        puVar14 = puVar14 + -4;
      } while (iVar9 != 0);
    }
LAB_00407eb8:
  } while (piVar13[0x10] <= unaff_EBX);
  iVar9 = *(int *)((int)fVar10 + 4);
  if (iVar9 != 0) {
    iVar11 = unaff_EBX - *piVar13;
    if (iVar11 < 0) {
      iVar11 = 0;
    }
    local_2c = (float)(piVar13[0x10] - *piVar13);
    if (local_2c == 0.0 || piVar13[0x10] < *piVar13) {
      fVar4 = 1.0;
    }
    else {
      fVar4 = (float)iVar11 / (float)(int)local_2c;
    }
    fVar5 = (float)piVar13[9];
    fVar6 = (float)piVar13[0x18];
    local_30 = fVar6 + fVar5;
    if ((int)local_30 * 2 != 0) {
      fVar7 = 1.0;
      if ((uint)((int)local_30 * 2) < 0x7f000001) {
        fVar7 = 1.0 / (2.0 - local_30);
      }
      else {
        fVar6 = (1.0 / fVar6) * local_30;
        fVar5 = local_30 * fVar5;
      }
      local_30 = fVar4;
      if ((int)fVar4 < (int)fVar5) {
        fVar4 = fVar4 * fVar4 * (fVar7 / fVar5);
        local_2c = fVar5;
      }
      else {
        local_2c = 1.0 - fVar4;
        fStack_28 = fVar6;
        if ((int)fVar6 < (int)local_2c) {
          fVar4 = ((fVar4 + fVar4) - fVar5) * fVar7;
        }
        else {
          fVar4 = 1.0 - local_2c * local_2c * (fVar7 / fVar6);
        }
      }
    }
    pfVar8 = (float *)((int)fVar10 + 0x68);
    do {
      pfVar1 = pfVar8 + 3;
      pfVar2 = pfVar8 + 2;
      pfVar3 = pfVar8 + 1;
      fVar5 = *pfVar8;
      pfVar8 = pfVar8 + 4;
      *(float *)((int)fVar10 + 0x2c) =
           ((*pfVar1 * fVar4 + *pfVar2) * fVar4 + *pfVar3) * fVar4 + fVar5;
      fVar10 = (float)((int)fVar10 + 4);
      iVar9 = iVar9 + -1;
    } while (iVar9 != 0);
  }
  puVar14 = (undefined4 *)((int)fStack_24 + 0x10);
  fStack_24 = 5.923259e-39;
  (*(code *)*puVar14)();
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_00408fff @ 00408fff size 246

undefined8 __fastcall FUN_00408fff(undefined4 param_1,undefined4 param_2)

{
  undefined2 *puVar1;
  float fVar2;
  undefined4 in_EAX;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int unaff_EBP;
  uint unaff_ESI;
  uint uVar8;
  undefined8 uVar9;
  
  DAT_0042a3e4 = *(int *)(unaff_EBP + 0x138);
  DAT_0042a3e8 = *(int *)(unaff_EBP + 0x13c);
  DAT_0042a3ec = DAT_0042a3e4 * 8;
  uVar9 = FUN_00401778(param_1,DAT_0042a3e8);
  puVar3 = (uint *)uVar9;
  iVar5 = 0;
  DAT_0042a3f0 = puVar3;
  do {
    iVar7 = 0;
    do {
      uVar6 = iVar5 * iVar5;
      iVar4 = iVar7 * iVar7 + uVar6;
      if (iVar4 != 0) {
        fVar2 = 181.01933 / SQRT((float)iVar4);
        uVar6 = (uint)ROUND((float)iVar7 * fVar2);
        uVar8 = (uint)ROUND((float)iVar5 * fVar2);
        if ((int)uVar6 < (int)uVar8) {
          if (0x7f < (int)uVar6) {
            uVar6 = 0x7f;
          }
          if ((int)uVar8 < 0x7f) {
            uVar8 = 0;
          }
        }
        else {
          if (0x7f < (int)uVar8) {
            uVar8 = 0x7f;
          }
          if ((int)uVar6 < 0x7f) {
            uVar6 = 0;
          }
        }
        uVar6 = uVar6 & 0x7f;
        unaff_ESI = uVar8 & 0x7f;
      }
      *puVar3 = unaff_ESI << 0x18 | 0x7fff;
      unaff_ESI = 0x80 - unaff_ESI;
      iVar4 = unaff_ESI * uVar6 * 2;
      if (iVar4 == 0x8000) {
        iVar4 = 0x7fff;
      }
      puVar1 = (undefined2 *)((int)puVar3 + 6);
      *(short *)(puVar3 + 1) = (short)iVar4;
      iVar4 = (0x80 - uVar6) * unaff_ESI * 2;
      if (iVar4 == 0x8000) {
        iVar4 = 0x7fff;
      }
      puVar3 = puVar3 + 2;
      *puVar1 = (short)iVar4;
      iVar7 = iVar7 + 1;
    } while (iVar7 != DAT_0042a3e4);
    iVar5 = iVar5 + 1;
  } while (iVar5 != DAT_0042a3e8);
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_004099bd @ 004099bd size 79

void __fastcall FUN_004099bd(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined8 uVar2;
  
  uVar2 = FUN_00401778(param_1,param_2);
  puVar1 = (undefined4 *)((int)uVar2 + 0x1fU & 0xffffffe0);
  DAT_0042a3f8 = puVar1;
  puVar1[0x11] = puVar1 + 0x78;
  *puVar1 = 0x40695a;
  puVar1[0xd] = puVar1 + 0x90078;
  puVar1[0xe] = puVar1 + 0xa0078;
  FUN_0040d438();
  return;
}


// ===== FUN_00409a0c @ 00409a0c size 51

undefined8 __fastcall FUN_00409a0c(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 uVar3;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 uVar4;
  undefined4 extraout_EDX_00;
  int *unaff_EBP;
  byte *unaff_EDI;
  undefined8 uVar5;
  
  FUN_00406954();
  uVar3 = extraout_ECX;
  uVar4 = extraout_EDX;
  while( true ) {
    uVar5 = FUN_004016cc(uVar3,uVar4);
    iVar2 = (int)uVar5;
    if ((iVar2 < 0) || ((char)uVar5 == '\x1b')) break;
    bVar1 = *unaff_EDI;
    unaff_EDI = unaff_EDI + 1;
    iVar2 = 0;
    if (bVar1 == 0) break;
    (*(code *)((uint)*(ushort *)(&DAT_004299c7 + (uint)bVar1 * 2) + *unaff_EBP))();
    uVar3 = extraout_ECX_00;
    uVar4 = extraout_EDX_00;
  }
  return CONCAT44(param_2,iVar2);
}


// ===== FUN_00409a50 @ 00409a50 size 27

undefined8 __fastcall FUN_00409a50(undefined4 param_1,undefined4 param_2)

{
  byte *pbVar1;
  uint in_EAX;
  undefined4 extraout_ECX;
  int unaff_EBP;
  undefined4 local_4;
  
  FUN_00406954();
  pbVar1 = *(byte **)(unaff_EBP + 0x50);
  local_4 = in_EAX;
  if (pbVar1 != (byte *)0x0) {
    FUN_00409b72(extraout_ECX);
    local_4 = (uint)*pbVar1;
  }
  return CONCAT44(param_2,local_4);
}


// ===== FUN_00409b72 @ 00409b72 size 38

void __fastcall FUN_00409b72(undefined4 param_1)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  float fVar1;
  char *unaff_ESI;
  undefined8 uVar2;
  
  fVar1 = 0.0;
  if (*(float *)(unaff_ESI + 0x14) != 0.0) {
    uVar2 = FUN_00407e05(param_1,*(float *)(unaff_ESI + 0x14));
    fVar1 = *(float *)((int)((ulonglong)uVar2 >> 0x20) + 8);
    param_1 = extraout_ECX;
  }
  if (*unaff_ESI != '\0') {
    while (fVar1 != 0.0) {
      uVar2 = FUN_00407e05(param_1,fVar1);
      param_1 = extraout_ECX_00;
      fVar1 = *(float *)((int)((ulonglong)uVar2 >> 0x20) + 8);
    }
    (**(code **)(unaff_ESI + 0x10))();
  }
  return;
}


// ===== FUN_0040b804 @ 0040b804 size 8

void FUN_0040b804(void)

{
  return;
}


// ===== FUN_0040b80c @ 0040b80c size 17

undefined8 __fastcall FUN_0040b80c(undefined4 param_1,undefined4 param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  ulonglong uVar1;
  
  FUN_0040b804();
  uVar1 = FUN_0040eaec(extraout_ECX,extraout_EDX);
  return CONCAT44(param_2,(int)uVar1);
}


// ===== FUN_0040b81d @ 0040b81d size 48

void FUN_0040b81d(void)

{
  char cVar1;
  int iVar2;
  int unaff_EBP;
  char *pcVar3;
  undefined4 *puVar4;
  char *pcVar5;
  char *pcVar6;
  
  pcVar3 = (char *)&DAT_0042a0d8;
  puVar4 = (undefined4 *)(unaff_EBP + 0x2700);
  for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *(undefined4 *)pcVar3;
    pcVar3 = pcVar3 + 4;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = 0x40;
  cVar1 = '?';
  pcVar5 = (char *)((int)puVar4 + 1);
  do {
    pcVar3 = pcVar3 + -1;
    pcVar6 = pcVar5 + 1;
    *pcVar5 = *pcVar3;
    cVar1 = cVar1 + -1;
    pcVar5 = pcVar6;
  } while (cVar1 != '\0');
  cVar1 = -0x80;
  pcVar3 = (char *)(unaff_EBP + 0x2700);
  do {
    *pcVar6 = -*pcVar3;
    cVar1 = cVar1 + -1;
    pcVar3 = pcVar3 + 1;
    pcVar6 = pcVar6 + 1;
  } while (cVar1 != '\0');
  return;
}


// ===== FUN_0040b84d @ 0040b84d size 223

undefined8 __fastcall FUN_0040b84d(undefined4 param_1,undefined4 param_2)

{
  undefined2 uVar1;
  undefined4 in_EAX;
  int iVar2;
  int extraout_ECX;
  int iVar3;
  undefined2 *puVar4;
  int *unaff_ESI;
  int *piVar5;
  int *piVar6;
  undefined2 *puVar7;
  undefined2 *puVar8;
  undefined2 in_DS;
  undefined8 uVar9;
  
  uVar9 = FUN_00401778(param_1,param_2);
  iVar2 = (int)uVar9;
  iVar3 = 0x4000;
  DAT_0042a400 = iVar2;
  do {
    iVar3 = iVar3 + -1;
    *(undefined1 *)(iVar2 + iVar3) = 0;
  } while (iVar3 != 0);
  LOCK();
  *(char *)(iVar2 + 0x80) = (char)((uint)in_EAX >> 8);
  UNLOCK();
  *(undefined2 *)(iVar2 + 0x6c) = in_DS;
  *(undefined1 *)(iVar2 + 1) = 0x40;
  *(undefined4 *)(iVar2 + 0x7c) = 0x1234dc;
  *(char *)(iVar2 + 0x67) = (char)in_EAX;
  FUN_0040ea15();
  if (*unaff_ESI == 0x14d584d) {
    piVar5 = unaff_ESI;
    piVar6 = (int *)(iVar2 + 0x1b4);
    for (iVar3 = 0x51; iVar3 != 0; iVar3 = iVar3 + -1) {
      *piVar6 = *piVar5;
      piVar5 = piVar5 + 1;
      piVar6 = piVar6 + 1;
    }
    iVar3 = 0x102;
    do {
      *piVar6 = *piVar5;
      *piVar6 = *piVar6 + (int)unaff_ESI;
      iVar3 = iVar3 + -1;
      piVar5 = piVar5 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar3 != 0);
    uVar9 = FUN_00401778(0,unaff_ESI);
    *(undefined2 **)(iVar2 + 0x34) = (undefined2 *)uVar9;
    piVar5 = *(int **)(iVar2 + 0x2f8);
    puVar7 = (undefined2 *)uVar9;
    do {
      iVar2 = *(int *)(&LAB_0040c3ac + (uint)*(byte *)(piVar5 + 3) * 4);
      *piVar5 = (int)puVar7;
      (*(code *)(iVar2 + 0x40c3c8))();
      uVar1 = puVar7[-1];
      if ((*(byte *)((int)piVar5 + 0xd) & 8) == 0) {
LAB_0040b919:
        puVar8 = puVar7 + 1;
        *puVar7 = uVar1;
      }
      else {
        if ((*(byte *)((int)piVar5 + 0xd) & 0x10) == 0) {
          uVar1 = *(undefined2 *)(*piVar5 + piVar5[1] * 2);
          goto LAB_0040b919;
        }
        puVar4 = puVar7 + -1;
        iVar2 = piVar5[1];
        iVar3 = *piVar5;
        do {
          puVar4 = puVar4 + -1;
          puVar8 = puVar7 + 1;
          *puVar7 = *puVar4;
          puVar7 = puVar8;
        } while ((undefined2 *)(iVar2 * 2 + iVar3) < puVar4);
      }
      piVar5 = (int *)((int)piVar5 + 0x12);
      puVar7 = puVar8;
    } while (extraout_ECX != 1);
    FUN_0040e3b1();
    FUN_0040b81d();
  }
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_0040b92c @ 0040b92c size 82

undefined8 __fastcall FUN_0040b92c(undefined4 param_1,undefined4 param_2)

{
  longlong lVar1;
  int in_EAX;
  uint uVar2;
  
  uVar2 = in_EAX + 0x8000;
  lVar1 = (ulonglong)
          ((uint)((ulonglong)*(uint *)(&DAT_0042a178 + (uVar2 >> 0xc & 0xf) * 4) *
                 (ulonglong)*(ushort *)(&DAT_0042a158 + (uVar2 >> 8 & 0xf) * 2)) >> 0xf |
          (int)((ulonglong)*(uint *)(&DAT_0042a178 + (uVar2 >> 0xc & 0xf) * 4) *
                (ulonglong)*(ushort *)(&DAT_0042a158 + (uVar2 >> 8 & 0xf) * 2) >> 0x20) << 0x11) *
          (ulonglong)*(ushort *)(&DAT_0042a138 + (uVar2 >> 4 & 0xf) * 2);
  lVar1 = (ulonglong)((uint)lVar1 >> 0xf | (int)((ulonglong)lVar1 >> 0x20) << 0x11) *
          (ulonglong)*(ushort *)(&DAT_0042a118 + (uVar2 & 0xf) * 2);
  return CONCAT44(param_2,(uint)lVar1 >> 0xf | (int)((ulonglong)lVar1 >> 0x20) << 0x11);
}


// ===== FUN_0040b97e @ 0040b97e size 425

void FUN_0040b97e(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  int iVar5;
  short *psVar6;
  undefined4 *puVar7;
  int unaff_EBP;
  undefined4 *unaff_EDI;
  
  *(undefined1 *)(unaff_EBP + 0x27) = 0;
  *(undefined1 *)(unaff_EBP + 0x28) = 0;
  if (*(char *)(unaff_EBP + 0x24) == '\x03') {
    *(undefined1 *)(unaff_EBP + 0x27) = 1;
  }
  if (*(char *)(unaff_EBP + 0x24) == '\x05') {
    *(undefined1 *)(unaff_EBP + 0x27) = 1;
  }
  if (0xef < *(byte *)(unaff_EBP + 0x23)) {
    *(undefined1 *)(unaff_EBP + 0x27) = 1;
  }
  if ((*(char *)(unaff_EBP + 0x24) != '\x14') || (*(char *)(unaff_EBP + 0x25) != '\0')) {
    if (*(char *)(unaff_EBP + 0x21) != 'a') goto LAB_0040b9c2;
    *(undefined1 *)(unaff_EBP + 0x21) = 0;
  }
  *(undefined1 *)(unaff_EBP + 0x28) = 1;
  *(undefined1 *)((int)unaff_EDI + 0x2b) = 0;
LAB_0040b9c2:
  cVar1 = *(char *)(unaff_EBP + 0x22);
  if ((cVar1 != '\0') && (cVar1 != -1)) {
    *(char *)(unaff_EDI + 9) = cVar1;
  }
  if (*(char *)(unaff_EDI + 9) != '\0') {
    cVar1 = *(char *)(unaff_EBP + 0x21);
    if (cVar1 != '\0') {
      if (*(char *)(unaff_EBP + 0x22) != '\0') {
        *(undefined1 *)((int)unaff_EDI + 0x2b) = 1;
      }
      *(char *)(unaff_EDI + 0x1b) = cVar1;
      if ((*(char *)(unaff_EBP + 0x24) == '1') && (*(char *)(unaff_EBP + 0x25) != '\0')) {
        return;
      }
      bVar3 = cVar1 - 1;
      if (*(char *)(unaff_EBP + 0x27) == '\x01') {
        sVar4 = -((ushort)bVar3 * 0x100 + *(short *)((int)unaff_EDI + 0x29));
        unaff_EDI[0x10] = (int)CONCAT11((char)((ushort)sVar4 >> 8) + '0',(char)sVar4);
      }
      else {
        *(undefined1 *)((int)unaff_EDI + 0xe) = 1;
        psVar6 = (short *)((*(byte *)(unaff_EDI + 9) - 1) * 0xd0 + *(int *)(unaff_EBP + 0x2fc));
        bVar2 = *(byte *)(bVar3 + 2 + (int)psVar6);
        if (bVar2 == 0xff) {
          return;
        }
        puVar7 = (undefined4 *)
                 ((uint)(ushort)((ushort)bVar2 + *psVar6) * 0x12 + *(int *)(unaff_EBP + 0x2f8));
        *(undefined1 *)(unaff_EDI + 3) = 1;
        *(undefined1 *)((int)unaff_EDI + 0xf) = 1;
        *unaff_EDI = *puVar7;
        unaff_EDI[2] = puVar7[1];
        unaff_EDI[1] = puVar7[2];
        *(undefined1 *)((int)unaff_EDI + 0xd) = *(undefined1 *)((int)puVar7 + 0xd);
        if (*(char *)(unaff_EBP + 0x22) != '\0') {
          *(short **)((int)unaff_EDI + 0x25) = psVar6;
          *(undefined1 *)(unaff_EDI + 0xf) = *(undefined1 *)((int)puVar7 + 0xe);
          *(undefined1 *)((int)unaff_EDI + 0x3d) = *(undefined1 *)((int)puVar7 + 0xf);
        }
        sVar4 = *(short *)(puVar7 + 4);
        *(short *)((int)unaff_EDI + 0x29) = sVar4;
        sVar4 = -((ushort)bVar3 * 0x100 + sVar4);
        iVar5 = (int)CONCAT11((char)((ushort)sVar4 >> 8) + '0',(char)sVar4);
        unaff_EDI[7] = iVar5;
        unaff_EDI[8] = iVar5;
        unaff_EDI[0x10] = iVar5;
        unaff_EDI[4] = 0;
        *(undefined1 *)((int)unaff_EDI + 0x5b) = 0;
        *(undefined1 *)((int)unaff_EDI + 0x5f) = 0;
        *(undefined1 *)(unaff_EDI + 0x19) = 0;
        *(undefined1 *)((int)unaff_EDI + 0x69) = 0;
        *(undefined1 *)((int)unaff_EDI + 0x6f) = 0;
      }
    }
    if ((*(char *)((int)unaff_EDI + 0x2b) != '\0') && (*(char *)(unaff_EBP + 0x22) != '\0')) {
      if (*(char *)(unaff_EBP + 0x26) != '\x01') {
        *(undefined1 *)(unaff_EDI + 6) = *(undefined1 *)(unaff_EDI + 0xf);
        *(undefined1 *)((int)unaff_EDI + 0x19) = *(undefined1 *)(unaff_EDI + 0xf);
        if ((*(byte *)(unaff_EBP + 0x1c6) & 2) == 0) {
          *(undefined1 *)((int)unaff_EDI + 0x1a) = *(undefined1 *)((int)unaff_EDI + 0x3d);
          *(undefined1 *)((int)unaff_EDI + 0x1b) = *(undefined1 *)((int)unaff_EDI + 0x3d);
        }
      }
      *(undefined2 *)(unaff_EDI + 0xb) = 0x8000;
      *(undefined1 *)((int)unaff_EDI + 0x2e) = 0;
      *(undefined1 *)((int)unaff_EDI + 0x2f) = 0;
      unaff_EDI[0xc] = 0;
      *(undefined2 *)(unaff_EDI + 0xd) = 0;
      *(undefined4 *)((int)unaff_EDI + 0x36) = 0;
      *(undefined2 *)((int)unaff_EDI + 0x3a) = 0;
    }
    if (((*(char *)(unaff_EBP + 0x28) != '\0') && (*(char *)(unaff_EBP + 0x22) == '\0')) &&
       (*(char *)(*(int *)((int)unaff_EDI + 0x25) + 0x68) == '\0')) {
      *(undefined2 *)(unaff_EDI + 0xb) = 0;
    }
  }
  return;
}


// ===== FUN_0040bb4d @ 0040bb4d size 29

void FUN_0040bb4d(void)

{
  return;
}


// ===== FUN_0040bb6a @ 0040bb6a size 17

void FUN_0040bb6a(void)

{
  int in_EAX;
  
                    /* WARNING: Could not recover jumptable at 0x0040bb79. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(&UNK_0040bf79 + *(int *)(&DAT_0040c18c + in_EAX * 4)))();
  return;
}


// ===== FUN_0040bb7b @ 0040bb7b size 31

undefined8 __fastcall FUN_0040bb7b(undefined4 param_1,undefined4 param_2)

{
  uint in_EAX;
  int iVar1;
  int extraout_EDX;
  int unaff_EBP;
  
  iVar1 = *(int *)(unaff_EBP + 0x2c);
  if (*(uint *)(unaff_EBP + 0x30) <= in_EAX) {
    do {
      *(int *)(unaff_EBP + 0x30) = *(int *)(unaff_EBP + 0x30) + iVar1;
      FUN_0040bb9a();
      iVar1 = extraout_EDX;
    } while (*(uint *)(unaff_EBP + 0x30) <= in_EAX);
    FUN_0040e3e2();
  }
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_0040bb9a @ 0040bb9a size 839

void FUN_0040bb9a(void)

{
  ushort *puVar1;
  byte bVar2;
  ushort uVar3;
  undefined4 *puVar4;
  ushort uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int extraout_ECX;
  int extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 uVar9;
  int extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar10;
  byte *unaff_EBP;
  byte *pbVar11;
  byte *pbVar12;
  byte *pbVar13;
  undefined8 uVar14;
  
  unaff_EBP[5] = 0;
  pbVar13 = unaff_EBP + 0x700;
  iVar8 = 0;
  do {
    pbVar13[0x19] = pbVar13[0x18];
    pbVar13[0x1b] = pbVar13[0x1a];
    *(undefined4 *)(pbVar13 + 0x20) = *(undefined4 *)(pbVar13 + 0x1c);
    pbVar13 = pbVar13 + 0x100;
    iVar8 = iVar8 + 1;
  } while (iVar8 != *(int *)(unaff_EBP + 0x1c0));
  unaff_EBP[3] = unaff_EBP[3] + 1;
  if (unaff_EBP[3] != unaff_EBP[4]) goto LAB_0040bd23;
  unaff_EBP[3] = 0;
  if (unaff_EBP[0x20] != 0) {
    unaff_EBP[0x20] = unaff_EBP[0x20] - 1;
    goto LAB_0040bd23;
  }
  unaff_EBP[5] = 1;
  *(int *)(unaff_EBP + 8) = *(int *)(unaff_EBP + 8) + 1;
  if (*(int *)(unaff_EBP + 0x18) == -1) {
    if (*(uint *)(unaff_EBP + 0x10) <= *(uint *)(unaff_EBP + 8)) {
      *(int *)(unaff_EBP + 0x18) = *(int *)(unaff_EBP + 0x14) + 1;
      unaff_EBP[0x1c] = 0;
      unaff_EBP[0x1d] = 0;
      unaff_EBP[0x1e] = 0;
      unaff_EBP[0x1f] = 0;
      goto LAB_0040bc0f;
    }
  }
  else {
LAB_0040bc0f:
    if (*(int *)(unaff_EBP + 0x14) != *(int *)(unaff_EBP + 0x18)) {
      pbVar13 = unaff_EBP + 0x700;
      iVar8 = 0;
      do {
        pbVar13[0x62] = 0;
        pbVar13[99] = 0;
        pbVar13 = pbVar13 + 0x100;
        iVar8 = iVar8 + 1;
      } while (iVar8 != *(int *)(unaff_EBP + 0x1c0));
    }
    uVar6 = *(uint *)(unaff_EBP + 0x18);
    if (*(uint *)(unaff_EBP + 0x1b8) <= uVar6) {
      uVar6 = *(uint *)(unaff_EBP + 0x1bc);
    }
    *(uint *)(unaff_EBP + 0x14) = uVar6;
    *(undefined4 *)(unaff_EBP + 8) = *(undefined4 *)(unaff_EBP + 0x1c);
    unaff_EBP[0x18] = 0xff;
    unaff_EBP[0x19] = 0xff;
    unaff_EBP[0x1a] = 0xff;
    unaff_EBP[0x1b] = 0xff;
    puVar4 = *(undefined4 **)
              (unaff_EBP + (uint)unaff_EBP[*(int *)(unaff_EBP + 0x14) + 0x1f8] * 4 + 0x300);
    *(undefined4 *)(unaff_EBP + 0x10) = *puVar4;
    iVar8 = *(int *)(unaff_EBP + 0x1c);
    pbVar13 = (byte *)(puVar4 + 1);
    while (iVar8 != 0) {
      while( true ) {
        bVar2 = *pbVar13;
        if (bVar2 == 0) break;
        pbVar12 = pbVar13 + 1;
        if ((bVar2 & 0x20) != 0) {
          pbVar12 = pbVar13 + 3;
        }
        pbVar13 = pbVar12;
        if ((bVar2 & 0x40) != 0) {
          pbVar13 = pbVar13 + 1;
        }
        if ((bVar2 & 0x80) != 0) {
          pbVar13 = pbVar13 + 2;
        }
      }
      pbVar12 = unaff_EBP + 0x1c;
      *(int *)pbVar12 = *(int *)pbVar12 + -1;
      pbVar13 = pbVar13 + 1;
      iVar8 = *(int *)pbVar12;
    }
    *(byte **)(unaff_EBP + 0xc) = pbVar13;
  }
  pbVar12 = *(byte **)(unaff_EBP + 0xc);
  pbVar13 = unaff_EBP + 0x700;
  iVar8 = 0;
  do {
    unaff_EBP[0x21] = 0;
    unaff_EBP[0x22] = 0;
    unaff_EBP[0x23] = 0;
    unaff_EBP[0x24] = 0;
    unaff_EBP[0x25] = 0;
    pbVar13[0x3e] = 0xff;
    if ((*pbVar12 != 0) && ((*pbVar12 & 0x1f) == (byte)iVar8)) {
      pbVar11 = pbVar12 + 1;
      bVar2 = *pbVar12;
      if ((bVar2 & 0x20) != 0) {
        unaff_EBP[0x21] = *pbVar11;
        pbVar11 = pbVar12 + 3;
        unaff_EBP[0x22] = pbVar12[2];
      }
      pbVar12 = pbVar11;
      if ((bVar2 & 0x40) != 0) {
        pbVar12 = pbVar11 + 1;
        unaff_EBP[0x23] = *pbVar11;
      }
      if ((bVar2 & 0x80) != 0) {
        pbVar11 = pbVar12 + 1;
        unaff_EBP[0x24] = *pbVar12;
        pbVar12 = pbVar12 + 2;
        unaff_EBP[0x25] = *pbVar11;
      }
      unaff_EBP[0x26] = 0;
      FUN_0040b97e();
      bVar2 = unaff_EBP[0x23];
      unaff_EBP[0x23] = unaff_EBP[0x23] & 0xf;
      pbVar13[0x3f] = bVar2 >> 4;
      FUN_0040bb6a();
      iVar8 = extraout_ECX;
      if (unaff_EBP[0x24] < 0x34) {
        pbVar13[0x3e] = unaff_EBP[0x24];
        FUN_0040bb6a();
        iVar8 = extraout_ECX_00;
      }
    }
    pbVar13 = pbVar13 + 0x100;
    iVar8 = iVar8 + 1;
  } while (iVar8 != *(int *)(unaff_EBP + 0x1c0));
  *(byte **)(unaff_EBP + 0xc) = pbVar12 + 1;
LAB_0040bd23:
  pbVar13 = unaff_EBP + 0x700;
  do {
    FUN_0040bb6a();
    uVar9 = extraout_ECX_01;
    uVar10 = extraout_EDX;
    if (pbVar13[0x3e] < 0x34) {
      FUN_0040bb6a();
      uVar9 = extraout_ECX_02;
      uVar10 = extraout_EDX_00;
    }
    iVar8 = *(int *)(pbVar13 + 0x25);
    if (iVar8 != 0) {
      pbVar13[0x19] =
           (byte)((uint)(ushort)(((ushort)((ushort)pbVar13[0x19] * (ushort)unaff_EBP[1]) >> 6 & 0xff
                                 ) * (ushort)*unaff_EBP) * (uint)*(ushort *)(pbVar13 + 0x2c) >> 0x14
                 );
      if (pbVar13[0x2b] == 0) {
        uVar3 = *(ushort *)(iVar8 + 0x62);
        puVar1 = (ushort *)(pbVar13 + 0x2c);
        uVar5 = *puVar1;
        *puVar1 = *puVar1 - uVar3;
        if (uVar5 < uVar3) {
          pbVar13[0x2c] = 0;
          pbVar13[0x2d] = 0;
        }
      }
      iVar7 = *(int *)(pbVar13 + 0x30);
      if ((*(short *)(pbVar13 + 0x34) != 0) && ((char)iVar7 == *(char *)(iVar8 + 0x6b))) {
        iVar7 = CONCAT31((int3)((uint)iVar7 >> 8),*(undefined1 *)(iVar8 + 0x6a));
        *(int *)(pbVar13 + 0x30) = iVar7;
      }
      puVar1 = (ushort *)(iVar8 + 0x6c + iVar7 * 4);
      if ((char)iVar7 == *(char *)(iVar8 + 0x68)) {
        pbVar13[0x19] = (byte)((ushort)((ushort)(byte)puVar1[1] * (ushort)pbVar13[0x19]) >> 6);
      }
      else {
        pbVar13[0x19] =
             (byte)((ushort)((ushort)(byte)((char)(((int)(short)(puVar1[3] - puVar1[1]) *
                                                   (int)*(short *)(pbVar13 + 0x34)) /
                                                  (int)(short)*puVar1) + (char)puVar1[1]) *
                            (ushort)pbVar13[0x19]) >> 6);
        if ((((*(short *)(pbVar13 + 0x34) != 0) || (pbVar13[0x2b] == 0)) ||
            (uVar5 = 0, (char)*(undefined4 *)(pbVar13 + 0x30) != *(char *)(iVar8 + 0x69))) &&
           (uVar5 = *(short *)(pbVar13 + 0x34) + 1, *puVar1 <= uVar5)) {
          uVar5 = 0;
          *(int *)(pbVar13 + 0x30) = *(int *)(pbVar13 + 0x30) + 1;
        }
        *(ushort *)(pbVar13 + 0x34) = uVar5;
      }
      iVar7 = *(int *)(pbVar13 + 0x36);
      if ((*(short *)(pbVar13 + 0x3a) != 0) && ((char)iVar7 == *(char *)(iVar8 + 0x9f))) {
        iVar7 = CONCAT31((int3)((uint)iVar7 >> 8),*(undefined1 *)(iVar8 + 0x9e));
        *(int *)(pbVar13 + 0x36) = iVar7;
      }
      puVar1 = (ushort *)(iVar8 + 0xa0 + iVar7 * 4);
      if ((char)iVar7 == *(char *)(iVar8 + 0x9c)) {
        pbVar13[0x1b] =
             pbVar13[0x1b] +
             (char)((ushort)((short)(char)((char)puVar1[1] + -0x20) *
                            (short)(char)(pbVar13[0x1b] ^ (char)pbVar13[0x1b] >> 7)) >> 5);
      }
      else {
        pbVar13[0x1b] =
             pbVar13[0x1b] +
             (char)((ushort)((short)(char)((char)((short)((puVar1[3] - puVar1[1]) *
                                                         *(short *)(pbVar13 + 0x3a)) /
                                                 (short)(char)*puVar1) + (char)puVar1[1] + -0x20) *
                            (short)(char)(pbVar13[0x1b] ^ (char)pbVar13[0x1b] >> 7)) >> 5);
        if ((((*(short *)(pbVar13 + 0x3a) != 0) || (pbVar13[0x2b] == 0)) ||
            (uVar5 = 0, (char)*(undefined4 *)(pbVar13 + 0x36) != *(char *)(iVar8 + 0x9d))) &&
           (uVar5 = *(short *)(pbVar13 + 0x3a) + 1, *puVar1 <= uVar5)) {
          uVar5 = 0;
          *(int *)(pbVar13 + 0x36) = *(int *)(pbVar13 + 0x36) + 1;
        }
        *(ushort *)(pbVar13 + 0x3a) = uVar5;
      }
      if (pbVar13[0x2f] < *(byte *)(iVar8 + 0x65)) {
        pbVar13[0x2f] = pbVar13[0x2f] + 1;
      }
      uVar14 = FUN_0040bb4d();
      uVar10 = (undefined4)((ulonglong)uVar14 >> 0x20);
      *(int *)(pbVar13 + 0x20) = (int)uVar14;
      pbVar13[0x2e] = pbVar13[0x2e] + *(char *)(iVar8 + 0x67);
      uVar9 = extraout_ECX_03;
    }
    uVar14 = FUN_0040b92c(uVar9,uVar10);
    *(uint *)(pbVar13 + 0x14) = (uint)((int)uVar14 << 8) / 0x1ee;
    pbVar13 = pbVar13 + 0x100;
  } while (extraout_ECX_04 + 1 != *(int *)(unaff_EBP + 0x1c0));
  return;
}


// ===== FUN_0040bee1 @ 0040bee1 size 131

undefined4 FUN_0040bee1(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 *unaff_EBP;
  undefined1 *puVar4;
  undefined8 uVar5;
  
  uVar1 = FUN_0040b804();
  *(uint *)(unaff_EBP + 0x18) = uVar1 >> 6;
  *(uint *)(unaff_EBP + 0x1c) = uVar1 & 0x3f;
  *(uint *)(unaff_EBP + 0x14) = uVar1 >> 6;
  *(undefined4 *)(unaff_EBP + 8) = 0;
  puVar4 = unaff_EBP + 0x700;
  iVar2 = 0;
  do {
    puVar4[0xe] = 1;
    puVar4[0x1a] = unaff_EBP[iVar2 + 0x1d8];
    puVar4 = puVar4 + 0x100;
    iVar2 = iVar2 + 1;
  } while ((char)iVar2 != ' ');
  *unaff_EBP = 0x40;
  unaff_EBP[2] = 0;
  unaff_EBP[4] = unaff_EBP[0x1c4];
  unaff_EBP[3] = unaff_EBP[0x1c4] + -1;
  *(undefined4 *)(unaff_EBP + 0x30) = 0;
  uVar3 = (undefined4)(0x2d86bf % (ulonglong)(byte)unaff_EBP[0x1c5]);
  *(int *)(unaff_EBP + 0x2c) = (int)(0x2d86bf / (ulonglong)(byte)unaff_EBP[0x1c5]);
  if (unaff_EBP[0x68] == '\0') {
    unaff_EBP[0x68] = 1;
    uVar3 = FUN_0040e808(iVar2,uVar3);
    return uVar3;
  }
  uVar5 = FUN_0040eb5f(iVar2,uVar3);
  return (int)uVar5;
}


// ===== FUN_0040bf64 @ 0040bf64 size 21

undefined8 __fastcall FUN_0040bf64(undefined4 param_1,undefined4 param_2)

{
  undefined4 in_EAX;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  FUN_0040b804();
  FUN_0040e9a4(extraout_ECX,extraout_EDX);
  FUN_004017a9(extraout_ECX_00,extraout_EDX_00);
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_0040c4e4 @ 0040c4e4 size 7

void FUN_0040c4e4(void)

{
  return;
}


// ===== FUN_0040c4eb @ 0040c4eb size 27

undefined8 __fastcall FUN_0040c4eb(undefined4 param_1,undefined4 param_2)

{
  undefined4 in_EAX;
  char *pcVar1;
  undefined4 uVar2;
  
  DAT_0042a404 = in_EAX;
  pcVar1 = FUN_004012b8();
  uVar2 = 0;
  if (pcVar1 != (char *)0x0) {
    uVar2 = FUN_004017d3();
  }
  return CONCAT44(param_2,uVar2);
}


// ===== FUN_0040c506 @ 0040c506 size 13

undefined8 __fastcall FUN_0040c506(undefined4 param_1,undefined4 param_2)

{
  undefined4 in_EAX;
  
  FUN_0040c4e4();
  FUN_004014da();
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_0040c76e @ 0040c76e size 21

void FUN_0040c76e(void)

{
  int in_EAX;
  int unaff_EBP;
  
  *(undefined **)(unaff_EBP + 0x48) = &UNK_0040c513 + *(int *)(&LAB_0040c8ae + in_EAX * 4);
  return;
}


// ===== FUN_0040d438 @ 0040d438 size 7

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0040d438(void)

{
  undefined4 in_EAX;
  
  _DAT_0042a210 = in_EAX;
  return;
}


// ===== FUN_0040e338 @ 0040e338 size 109

void __fastcall FUN_0040e338(undefined4 param_1)

{
  longlong lVar1;
  int iVar2;
  int unaff_EBP;
  int iVar3;
  undefined8 uVar4;
  
  lVar1 = CONCAT44(*(uint *)(unaff_EBP + 0x7c) >> 0x10,*(uint *)(unaff_EBP + 0x7c) << 0x10);
  *(int *)(unaff_EBP + 0x88) = (int)(lVar1 / (longlong)*(int *)(unaff_EBP + 0x84));
  uVar4 = FUN_00401778(param_1,(int)(lVar1 % (longlong)*(int *)(unaff_EBP + 0x84)));
  *(int *)(unaff_EBP + 0x8c) = (int)uVar4;
  iVar2 = *(int *)(unaff_EBP + 0x1c0);
  iVar3 = unaff_EBP + 0x700;
  do {
    *(int *)(iVar3 + 0x74) = unaff_EBP;
    *(undefined4 *)(iVar3 + 0x78) = 0;
    *(undefined4 *)(iVar3 + 0x7c) = 0;
    *(undefined4 *)(iVar3 + 0x80) = 0;
    *(undefined4 *)(iVar3 + 0x84) = 0;
    *(undefined4 *)(iVar3 + 0x88) = 0;
    *(undefined4 *)(iVar3 + 0x8c) = 0;
    *(undefined4 *)(iVar3 + 0x90) = 0;
    *(undefined4 *)(iVar3 + 0x94) = 0;
    iVar3 = iVar3 + 0x100;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}


// ===== FUN_0040e3a5 @ 0040e3a5 size 12

undefined8 __fastcall FUN_0040e3a5(undefined4 param_1,undefined4 param_2)

{
  undefined8 uVar1;
  
  uVar1 = FUN_004017a9(param_1,param_2);
  return uVar1;
}


// ===== FUN_0040e3b1 @ 0040e3b1 size 49

void FUN_0040e3b1(void)

{
  int iVar1;
  int iVar2;
  int unaff_EBP;
  int *piVar3;
  
  piVar3 = *(int **)(unaff_EBP + 0x2f8);
  iVar2 = *(int *)(unaff_EBP + 0x1cc);
  do {
    iVar1 = piVar3[2];
    if ((*(byte *)((int)piVar3 + 0xd) & 0x10) != 0) {
      iVar1 = (iVar1 * 2 - piVar3[1]) + -1;
    }
    piVar3[2] = iVar1 * 2 + *piVar3;
    piVar3[1] = piVar3[1] * 2 + *piVar3;
    piVar3 = (int *)((int)piVar3 + 0x12);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}


// ===== FUN_0040e3e2 @ 0040e3e2 size 297

void FUN_0040e3e2(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int unaff_EBP;
  int *piVar5;
  
  iVar3 = *(int *)(unaff_EBP + 0x1c0);
  piVar5 = (int *)(unaff_EBP + 0x700);
  do {
    if ((char)piVar5[3] != '\0') {
      if (*(char *)((int)piVar5 + 0xe) != '\0') {
        *(undefined1 *)((int)piVar5 + 0xe) = 0;
        piVar5[0x20] = 0;
        piVar5[0x1f] = 0;
      }
      iVar2 = piVar5[4];
      if (iVar2 == -1) {
        iVar4 = 0;
        iVar2 = 0;
        if (piVar5[0x20] != 0 || piVar5[0x1f] != 0) goto LAB_0040e43e;
      }
      else {
        piVar5[4] = -1;
        uVar1 = iVar2 * 2 + *piVar5;
        if ((uint)piVar5[1] <= uVar1) {
          uVar1 = piVar5[1];
        }
        piVar5[0x1d] = uVar1;
        piVar5[0x1e] = 0;
LAB_0040e43e:
        uVar1 = (uint)(((ulonglong)(uint)piVar5[5] * 0x25aee) /
                      (ulonglong)*(uint *)(unaff_EBP + 0x84));
        piVar5[0x20] = uVar1 << 0x10;
        piVar5[0x1f] = uVar1 >> 0x10;
        uVar1 = (uint)*(byte *)((int)piVar5 + 0x1b);
        if ((*(uint *)(unaff_EBP + 0x80) & 2) != 0) {
          uVar1 = 0x80;
        }
        iVar2 = (int)((uVar1 >> 1) * (uint)*(byte *)((int)piVar5 + 0x19)) >> 1;
        iVar4 = (int)((0x80 - (uVar1 >> 1)) * (uint)*(byte *)((int)piVar5 + 0x19)) >> 1;
      }
      iVar2 = iVar2 - piVar5[0x21];
      iVar4 = iVar4 - piVar5[0x22];
      if ((((iVar2 < 0x301) && (-0x301 < iVar2)) && (iVar4 < 0x301)) && (-0x301 < iVar4)) {
        piVar5[0x21] = iVar2 + piVar5[0x21];
        piVar5[0x22] = iVar4 + piVar5[0x22];
        piVar5[0x23] = 0;
        piVar5[0x24] = 0;
        piVar5[0x25] = 0;
      }
      else {
        piVar5[0x23] = iVar2 >> 8;
        piVar5[0x24] = iVar4 >> 8;
        piVar5[0x25] = 0x100;
      }
    }
    piVar5 = piVar5 + 0x40;
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) {
      return;
    }
  } while( true );
}


// ===== FUN_0040e50b @ 0040e50b size 85

void FUN_0040e50b(void)

{
  uint uVar1;
  uint unaff_EBX;
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + 0x80) & 4) == 0) {
    unaff_EBX = unaff_EBX >> 1;
  }
  if ((*(uint *)(unaff_EBP + 0x80) & 2) == 0) {
    unaff_EBX = unaff_EBX >> 1;
  }
  uVar1 = (uint)(((ulonglong)*(uint *)(unaff_EBP + 0x2c) * (ulonglong)*(uint *)(unaff_EBP + 0x84)) /
                0x2469b8) & 0xfffffffe;
  if (0x3fff < (int)uVar1) {
    uVar1 = 0x4000;
  }
  for (; (int)uVar1 < (int)unaff_EBX; unaff_EBX = unaff_EBX - uVar1) {
    FUN_0040e594();
  }
  FUN_0040e594();
  return;
}


// ===== FUN_0040e560 @ 0040e560 size 52

undefined8 __fastcall FUN_0040e560(undefined4 param_1,undefined4 param_2)

{
  longlong lVar1;
  int in_EAX;
  int unaff_EBP;
  
  if ((*(uint *)(unaff_EBP + 0x80) & 4) == 0) {
    in_EAX = in_EAX >> 1;
  }
  if ((*(uint *)(unaff_EBP + 0x80) & 2) == 0) {
    in_EAX = in_EAX >> 1;
  }
  lVar1 = (longlong)(*(int *)(unaff_EBP + 0x90) - in_EAX) * (longlong)*(int *)(unaff_EBP + 0x88);
  return CONCAT44(param_2,(uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10);
}


// ===== FUN_0040e594 @ 0040e594 size 626

void FUN_0040e594(void)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  ulonglong uVar7;
  int in_EAX;
  int iVar8;
  uint extraout_ECX;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  uint uVar14;
  int unaff_EBP;
  uint uVar15;
  undefined8 *puVar16;
  short *unaff_EDI;
  undefined8 *puVar17;
  short sVar18;
  short sVar20;
  undefined8 uVar19;
  short sVar21;
  undefined2 uVar23;
  ulonglong uVar22;
  int iVar24;
  undefined8 uVar25;
  short sVar26;
  short sVar29;
  short sVar30;
  undefined8 uVar27;
  ulonglong uVar28;
  short sVar31;
  
  if (in_EAX == 0) {
    return;
  }
  iVar8 = in_EAX + *(int *)(unaff_EBP + 0x90);
  *(int *)(unaff_EBP + 0x90) = iVar8;
  FUN_0040bb7b(in_EAX,(int)((ulonglong)((longlong)iVar8 * (longlong)*(int *)(unaff_EBP + 0x88)) >>
                           0x20));
  uVar19 = 0;
  iVar12 = *(int *)(unaff_EBP + 0x1c0);
  iVar8 = unaff_EBP + 0x700;
  do {
    if ((*(int *)(iVar8 + 0x94) < 1) && (*(int *)(iVar8 + 0x7c) == 0 && *(int *)(iVar8 + 0x80) == 0)
       ) {
      uVar2 = **(undefined4 **)(iVar8 + 0x74);
      uVar27 = packssdw(*(undefined8 *)(iVar8 + 0x84),*(undefined8 *)(iVar8 + 0x84));
      uVar23 = (undefined2)((uint)uVar2 >> 0x10);
      sVar21 = (short)uVar2;
      uVar25 = pmulhw(CONCAT44((int)(CONCAT26(uVar23,CONCAT24(uVar23,uVar2)) >> 0x20),
                               CONCAT22(sVar21,sVar21)),uVar27);
      uVar19 = CONCAT44((int)((ulonglong)uVar19 >> 0x20) +
                        CONCAT22((short)((ulonglong)uVar25 >> 0x10),
                                 sVar21 * (short)((ulonglong)uVar27 >> 0x10)),
                        (int)uVar19 + CONCAT22((short)uVar25,sVar21 * (short)uVar27));
    }
    iVar8 = iVar8 + 0x100;
    iVar12 = iVar12 + -1;
  } while (iVar12 != 0);
  puVar16 = *(undefined8 **)(unaff_EBP + 0x8c);
  uVar9 = extraout_ECX;
  do {
    *puVar16 = uVar19;
    puVar16 = puVar16 + 1;
    uVar9 = uVar9 - 1;
  } while (uVar9 != 0);
  puVar16 = *(undefined8 **)(unaff_EBP + 0x8c);
  iVar12 = *(int *)(unaff_EBP + 0x1c0);
  iVar8 = unaff_EBP + 0x700;
  do {
    uVar7 = DAT_0042a3b4;
    uVar9 = *(uint *)(iVar8 + 0x80);
    if ((*(int *)(iVar8 + 0x7c) != 0 || uVar9 != 0) || (0 < *(int *)(iVar8 + 0x94))) {
      uVar28 = packssdw(*(undefined8 *)(iVar8 + 0x84),*(undefined8 *)(iVar8 + 0x84));
      uVar19 = packssdw(*(undefined8 *)(iVar8 + 0x8c),*(undefined8 *)(iVar8 + 0x8c));
      uVar11 = *(uint *)(iVar8 + 4) >> 1;
      uVar15 = *(uint *)(iVar8 + 0x74) >> 1;
      uVar10 = extraout_ECX;
      uVar13 = *(uint *)(iVar8 + 0x78);
      puVar17 = puVar16;
      do {
        uVar2 = *(undefined4 *)(uVar15 * 2);
        uVar14 = uVar13 + uVar9;
        uVar23 = (undefined2)(uVar13 >> 0x10);
        uVar3 = CONCAT22(uVar23,uVar23);
        uVar15 = uVar15 + *(int *)(iVar8 + 0x7c) + (uint)CARRY4(uVar13,uVar9);
        if (uVar11 <= uVar15) {
          if ((*(byte *)(iVar8 + 0xd) & 8) == 0) {
            *(undefined4 *)(iVar8 + 0x7c) = 0;
            uVar14 = 0;
            *(undefined4 *)(iVar8 + 0x80) = 0;
            uVar9 = 0;
            uVar15 = uVar11;
          }
          else {
            uVar14 = 0;
            uVar15 = *(uint *)(iVar8 + 8) >> 1;
          }
        }
        uVar22 = CONCAT44(uVar3,uVar3) ^ uVar7;
        uVar25 = pmulhw(uVar28,CONCAT26((ushort)(uVar22 >> 0x31),
                                        CONCAT24((ushort)(uVar22 >> 0x20) >> 1,
                                                 CONCAT22((ushort)(uVar22 >> 0x10) >> 1,
                                                          (ushort)uVar22 >> 1))));
        sVar20 = (short)((uint)uVar2 >> 0x10);
        sVar18 = (short)uVar2;
        sVar21 = (short)uVar25 * 2;
        sVar4 = (short)((ulonglong)uVar25 >> 0x10) * 2;
        sVar5 = (short)((ulonglong)uVar25 >> 0x20) * 2;
        sVar6 = (short)((ulonglong)uVar25 >> 0x30) * 2;
        uVar27 = pmulhw(CONCAT44((int)(CONCAT26(sVar20,CONCAT24(sVar20,uVar2)) >> 0x20),
                                 CONCAT22(sVar18,sVar18)),
                        CONCAT26(sVar6,CONCAT24(sVar5,CONCAT22(sVar4,sVar21))));
        sVar26 = (short)uVar28 + (short)uVar19;
        sVar29 = (short)(uVar28 >> 0x10) + (short)((ulonglong)uVar19 >> 0x10);
        sVar30 = (short)(uVar28 >> 0x20) + (short)((ulonglong)uVar19 >> 0x20);
        sVar31 = (short)(uVar28 >> 0x30) + (short)((ulonglong)uVar19 >> 0x30);
        iVar24 = CONCAT22((short)((ulonglong)uVar27 >> 0x20),sVar20 * sVar5);
        uVar25 = *puVar17;
        uVar28 = CONCAT26(sVar31,CONCAT24(sVar30,CONCAT22(sVar29,sVar26))) &
                 CONCAT26(-(ushort)(0 < sVar31),
                          CONCAT24(-(ushort)(0 < sVar30),
                                   CONCAT22(-(ushort)(0 < sVar29),-(ushort)(0 < sVar26))));
        piVar1 = (int *)(iVar8 + 0x94);
        *piVar1 = *piVar1 + -1;
        if (*piVar1 == 0) {
          uVar19 = 0;
          *(undefined8 *)(iVar8 + 0x8c) = 0;
        }
        *puVar17 = CONCAT44(CONCAT22((short)((ulonglong)uVar27 >> 0x10),sVar18 * sVar4) +
                            (int)((ulonglong)uVar25 >> 0x20) +
                            (int)(CONCAT26((short)((ulonglong)uVar27 >> 0x30),
                                           CONCAT24(sVar20 * sVar6,iVar24)) >> 0x20),
                            CONCAT22((short)uVar27,sVar18 * sVar21) + (int)uVar25 + iVar24);
        uVar10 = uVar10 - 1;
        uVar13 = uVar14;
        puVar17 = puVar17 + 1;
      } while (uVar10 != 0);
      *(uint *)(iVar8 + 0x78) = uVar14;
      *(uint *)(iVar8 + 0x74) = uVar15 * 2;
      *(ulonglong *)(iVar8 + 0x84) =
           (ulonglong)CONCAT24((short)(uVar28 >> 0x10),(int)uVar28) & 0xffffffff0000ffff;
    }
    iVar8 = iVar8 + 0x100;
    iVar12 = iVar12 + -1;
  } while (iVar12 != 0);
  puVar16 = *(undefined8 **)(unaff_EBP + 0x8c);
  uVar9 = extraout_ECX >> 1;
  if ((*(uint *)(unaff_EBP + 0x80) & 4) == 0) {
    if ((*(uint *)(unaff_EBP + 0x80) & 2) == 0) {
      do {
        uVar19 = *puVar16;
        puVar17 = puVar16 + 1;
        puVar16 = puVar16 + 2;
        uVar19 = packssdw(CONCAT44((int)((longlong)uVar19 >> 0x2e),(int)uVar19 >> 0xe),
                          CONCAT44((int)((longlong)*puVar17 >> 0x2e),(int)*puVar17 >> 0xe));
        uVar9 = uVar9 - 1;
        *(undefined8 *)unaff_EDI = uVar19;
        unaff_EDI = unaff_EDI + 4;
      } while (uVar9 != 0);
      return;
    }
    do {
      uVar19 = *puVar16;
      puVar17 = puVar16 + 1;
      puVar16 = puVar16 + 2;
      uVar19 = CONCAT44((int)((longlong)*puVar17 >> 0x2f) + ((int)*puVar17 >> 0xf),
                        (int)((longlong)uVar19 >> 0x2f) + ((int)uVar19 >> 0xf));
      uVar19 = packssdw(uVar19,uVar19);
      uVar9 = uVar9 - 1;
      *(int *)unaff_EDI = (int)uVar19;
      unaff_EDI = unaff_EDI + 2;
    } while (uVar9 != 0);
    return;
  }
  if ((*(uint *)(unaff_EBP + 0x80) & 2) == 0) {
    do {
      uVar19 = *puVar16;
      puVar17 = puVar16 + 1;
      puVar16 = puVar16 + 2;
      uVar19 = packssdw(CONCAT44((int)((longlong)uVar19 >> 0x36),(int)uVar19 >> 0x16),
                        CONCAT44((int)((longlong)*puVar17 >> 0x36),(int)*puVar17 >> 0x16));
      uVar19 = packsswb(uVar19,uVar19);
      *(uint *)unaff_EDI =
           CONCAT22((short)((ulonglong)uVar19 >> 0x10) + -0x7f80,(short)uVar19 + -0x7f80);
      unaff_EDI = unaff_EDI + 2;
      uVar9 = uVar9 - 1;
    } while (uVar9 != 0);
    return;
  }
  do {
    uVar19 = *puVar16;
    puVar17 = puVar16 + 1;
    puVar16 = puVar16 + 2;
    uVar19 = CONCAT44((int)((longlong)*puVar17 >> 0x37) + ((int)*puVar17 >> 0x17),
                      (int)((longlong)uVar19 >> 0x37) + ((int)uVar19 >> 0x17));
    uVar19 = packssdw(uVar19,uVar19);
    uVar19 = packsswb(uVar19,uVar19);
    uVar9 = uVar9 - 1;
    *unaff_EDI = (short)uVar19 + -0x7f80;
    unaff_EDI = unaff_EDI + 1;
  } while (uVar9 != 0);
  return;
}


// ===== FUN_0040e808 @ 0040e808 size 330

void __fastcall FUN_0040e808(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *in_EAX;
  int iVar3;
  int iVar4;
  HANDLE hThread;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  int extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 uVar5;
  undefined2 *puVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int unaff_EBP;
  undefined8 uVar7;
  
  if (*(char *)(unaff_EBP + 0x67) == '\0') {
    uVar7 = DirectSoundCreate();
    param_2 = (undefined4)((ulonglong)uVar7 >> 0x20);
    param_1 = extraout_ECX;
    if ((int)uVar7 == 0) {
      *(int **)(unaff_EBP + 0x94) = in_EAX;
      iVar4 = *in_EAX;
      iVar3 = (**(code **)(iVar4 + 0x18))();
      if (iVar3 == 0) {
        puVar1 = (undefined4 *)(unaff_EBP + 0x3300);
        *puVar1 = 0x14;
        *(undefined4 *)(unaff_EBP + 0x3304) = 1;
        uVar7 = FUN_0040e952(extraout_ECX_00,(undefined2 *)(unaff_EBP + 0x3314));
        uVar5 = (undefined4)((ulonglong)uVar7 >> 0x20);
        uVar7 = CONCAT44(puVar1,in_EAX);
        iVar3 = (**(code **)(iVar4 + 0xc))();
        puVar6 = (undefined2 *)((ulonglong)uVar7 >> 0x20);
        if (iVar3 == 0) {
          *(int **)(unaff_EBP + 0x98) = (int *)uVar7;
          iVar3 = *(int *)uVar7;
          do {
            iVar3 = (**(code **)(iVar3 + 0x38))(uVar7);
            puVar6 = (undefined2 *)((ulonglong)uVar7 >> 0x20);
            if (iVar3 == 0) goto LAB_0040e8b3;
            *(int *)(unaff_EBP + 0x80) = *(int *)(unaff_EBP + 0x80) + 1;
            uVar7 = FUN_0040e952(extraout_ECX_01,puVar6);
            iVar3 = extraout_ECX_02;
          } while ((*(uint *)(unaff_EBP + 0x80) & 8) == 0);
          LOCK();
          piVar2 = *(int **)(unaff_EBP + 0x98);
          *(undefined4 *)(unaff_EBP + 0x98) = 0;
          UNLOCK();
          puVar6 = (undefined2 *)((ulonglong)uVar7 >> 0x20);
          (**(code **)(*piVar2 + 8))();
        }
LAB_0040e8b3:
        *(undefined4 *)(unaff_EBP + 0x3304) = 0x1c000;
        *(undefined2 **)(unaff_EBP + 0x3310) = puVar6;
        iVar3 = (*(uint *)(puVar6 + 4) & 0x3ffffffc) << 2;
        *(int *)(unaff_EBP + 0xa4) = iVar3;
        *(int *)(unaff_EBP + 0x3308) = iVar3;
        iVar4 = (**(code **)(iVar4 + 0xc))(in_EAX,puVar1,&stack0xffffffdc,0);
        if (iVar4 == 0) {
          *(undefined4 *)(unaff_EBP + 0x9c) = uVar5;
          FUN_0040e338(extraout_ECX_03);
          InitializeCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
          *(undefined4 *)(unaff_EBP + 0xa8) = 0;
          FUN_0040ea58();
          hThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0x4000,
                                 (LPTHREAD_START_ROUTINE)&LAB_0040ea16,(LPVOID)0x0,0,
                                 (LPDWORD)&stack0xfffffff0);
          if (hThread != (HANDLE)0x0) {
            *(HANDLE *)(unaff_EBP + 0xa0) = hThread;
            SetThreadPriority(hThread,2);
            iVar4 = (**(code **)(**(int **)(unaff_EBP + 0x9c) + 0x30))();
            if (iVar4 == 0) {
              return;
            }
            TerminateThread(*(HANDLE *)(unaff_EBP + 0xa0),0);
            CloseHandle(*(HANDLE *)(unaff_EBP + 0xa0));
          }
          DeleteCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
          FUN_0040e3a5(extraout_ECX_04,extraout_EDX);
          LOCK();
          piVar2 = *(int **)(unaff_EBP + 0x9c);
          *(undefined4 *)(unaff_EBP + 0x9c) = 0;
          UNLOCK();
          (**(code **)(*piVar2 + 8))();
        }
        if (*(int **)(unaff_EBP + 0x98) != (int *)0x0) {
          (**(code **)(**(int **)(unaff_EBP + 0x98) + 8))();
        }
      }
      (**(code **)(**(int **)(unaff_EBP + 0x94) + 8))();
      param_1 = extraout_ECX_05;
      param_2 = extraout_EDX_00;
    }
  }
  uVar7 = FUN_004017e9(param_1,param_2);
  *(int *)(unaff_EBP + 0xa8) = (int)uVar7;
  return;
}


// ===== FUN_0040e952 @ 0040e952 size 82

undefined8 __fastcall FUN_0040e952(undefined4 param_1,undefined2 *param_2)

{
  uint uVar1;
  undefined4 in_EAX;
  uint uVar2;
  undefined2 uVar3;
  int unaff_EBP;
  int iVar4;
  
  uVar1 = *(uint *)(unaff_EBP + 0x80);
  uVar2 = 4;
  uVar3 = 0x10;
  param_2[1] = 2;
  *param_2 = 1;
  iVar4 = 0xac44;
  if ((uVar1 & 1) != 0) {
    iVar4 = 0x5622;
  }
  *(int *)(param_2 + 2) = iVar4;
  *(int *)(unaff_EBP + 0x84) = iVar4;
  if ((uVar1 >> 1 & 1) != 0) {
    param_2[1] = param_2[1] + -1;
    uVar2 = 2;
  }
  if ((uVar1 >> 2 & 1) != 0) {
    uVar2 = uVar2 >> 1;
    uVar3 = 8;
  }
  param_2[7] = uVar3;
  param_2[6] = (short)uVar2;
  *(uint *)(param_2 + 4) = iVar4 * uVar2;
  return CONCAT44(param_2,in_EAX);
}


// ===== FUN_0040e9a4 @ 0040e9a4 size 113

void __fastcall FUN_0040e9a4(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int unaff_EBP;
  undefined8 uVar2;
  
  piVar1 = *(int **)(unaff_EBP + 0x9c);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x48))(piVar1);
    TerminateThread(*(HANDLE *)(unaff_EBP + 0xa0),0);
    CloseHandle(*(HANDLE *)(unaff_EBP + 0xa0));
    DeleteCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
    FUN_0040e3a5(extraout_ECX,extraout_EDX);
    LOCK();
    piVar1 = *(int **)(unaff_EBP + 0x9c);
    *(undefined4 *)(unaff_EBP + 0x9c) = 0;
    UNLOCK();
    (**(code **)(*piVar1 + 8))(piVar1);
    piVar1 = *(int **)(unaff_EBP + 0x98);
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 8))(piVar1);
    }
    (**(code **)(**(int **)(unaff_EBP + 0x94) + 8))(*(int **)(unaff_EBP + 0x94));
    param_1 = extraout_ECX_00;
    param_2 = extraout_EDX_00;
  }
  uVar2 = FUN_004017e9(param_1,param_2);
  *(int *)(unaff_EBP + 0xa8) = (int)uVar2;
  return;
}


// ===== FUN_0040ea15 @ 0040ea15 size 1

void FUN_0040ea15(void)

{
  return;
}


// ===== FUN_0040ea58 @ 0040ea58 size 148

void FUN_0040ea58(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint unaff_EBX;
  int unaff_EBP;
  undefined4 uStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  uint uStack_c;
  int iStack_8;
  int iStack_4;
  
  uStack_c = unaff_EBX & 0xffffff00;
  piVar1 = *(int **)(unaff_EBP + 0x9c);
  iVar3 = *piVar1;
  iStack_8 = *(int *)(unaff_EBP + 0xa8);
  iStack_4 = uStack_c - iStack_8;
  if (iStack_4 != 0) {
    if ((int)uStack_c < iStack_8) {
      iStack_4 = *(int *)(unaff_EBP + 0xa4) - iStack_8;
      uStack_c = 0;
    }
    if (*(int *)(unaff_EBP + 0xa4) <= (int)uStack_c) {
      uStack_c = 0;
    }
    *(uint *)(unaff_EBP + 0xa8) = uStack_c;
    puStack_10 = (undefined1 *)&uStack_c;
    uStack_18 = 0x40ea98;
    piStack_14 = piVar1;
    (**(code **)(iVar3 + 0x24))();
    if (((uint)piStack_14 & 2) != 0) {
      uStack_18 = 0x40eaa8;
      piStack_14 = piVar1;
      iVar2 = (**(code **)(iVar3 + 0x50))();
      if (iVar2 != 0) {
        return;
      }
    }
    iVar3 = (**(code **)(iVar3 + 0x2c))
                      (piVar1,puStack_10,uStack_c,&uStack_18,&piStack_14,&puStack_10,&uStack_c,0);
    if (iVar3 == 0) {
      FUN_0040e50b();
      (**(code **)(**(int **)(unaff_EBP + 0x9c) + 0x4c))(*(int **)(unaff_EBP + 0x9c));
    }
  }
  return;
}


// ===== FUN_0040eaec @ 0040eaec size 115

ulonglong __fastcall FUN_0040eaec(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  int *extraout_EDX;
  int unaff_EBP;
  undefined8 uVar4;
  ulonglong uVar5;
  int **ppiVar6;
  int *piStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piStack_c = *(int **)(unaff_EBP + 0x9c);
  if (piStack_c != (int *)0x0) {
    ppiVar6 = &piStack_c;
    uStack_8 = param_2;
    uStack_4 = param_1;
    EnterCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
    piVar2 = piStack_c;
    iVar1 = *piStack_c;
    piStack_c = extraout_EDX;
    (**(code **)(iVar1 + 0x10))(piVar2);
    uVar4 = FUN_0040e560(ppiVar6,&stack0xfffffff0);
    uVar3 = (undefined4)uVar4;
    LeaveCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
    return CONCAT44((int)((ulonglong)uVar4 >> 0x20),uVar3);
  }
  uStack_4 = 0x40eb49;
  uVar4 = FUN_004017e9(param_1,param_2);
  *(undefined4 *)(unaff_EBP + 0x84) = 0xac44;
  uStack_4 = 0x40eb5e;
  uVar5 = FUN_0040bb7b(extraout_ECX,(int)((ulonglong)uVar4 >> 0x20));
  return uVar5;
}


// ===== FUN_0040eb5f @ 0040eb5f size 106

undefined8 __fastcall FUN_0040eb5f(undefined4 param_1,undefined4 param_2)

{
  undefined4 in_EAX;
  int unaff_EBP;
  undefined4 unaff_EDI;
  undefined8 uVar1;
  
  if (*(int *)(unaff_EBP + 0x9c) != 0) {
    EnterCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
    (**(code **)(**(int **)(unaff_EBP + 0x9c) + 0x48))(*(int **)(unaff_EBP + 0x9c));
    *(undefined4 *)(unaff_EBP + 0x90) = 0;
    *(undefined4 *)(unaff_EBP + 0xa8) = 0;
    FUN_0040ea58();
    (**(code **)(**(int **)(unaff_EBP + 0x9c) + 0x30))(*(int **)(unaff_EBP + 0x9c),0,0,1);
    LeaveCriticalSection((LPCRITICAL_SECTION)(unaff_EBP + 0xb4));
    return CONCAT44(unaff_EDI,unaff_EBP);
  }
  uVar1 = FUN_004017e9(param_1,param_2);
  *(int *)(unaff_EBP + 0xa8) = (int)uVar1;
  return CONCAT44(param_2,in_EAX);
}


