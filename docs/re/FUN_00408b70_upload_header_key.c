
void FUN_00408b70(void *param_1,size_t param_2)

{
  uint uVar1;
  ulonglong uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int in_ECX;
  uint uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int len;
  uint uVar11;
  undefined8 local_10;
  uint local_8;
  
  local_8 = DAT_00412014 ^ (uint)&stack0xfffffffc;
  builtin_strncpy((char *)(in_ECX + 0x16cc),"B2DD",4);
  builtin_strncpy((char *)(in_ECX + 0x16d0),"DDED",4);
  local_10 = CONCAT44(5,(uint)local_10);
  *(char *)(in_ECX + 0x16d4) = (char)((int)param_2 / 0xf);
  *(char *)(in_ECX + 0x16d5) = (char)(((int)param_2 / 3) % 5) + 'j';
  *(char *)(in_ECX + 0x16d6) = (char)(((int)param_2 % 0xf) % 3) + 'c';
  memcpy((void *)(in_ECX + 0x16d7),param_1,param_2);
  *(undefined8 *)(param_2 + 0x16d7 + in_ECX) = 0x3946444245453043;
  *(undefined4 *)(param_2 + 0x16df + in_ECX) = 0x37423545;
  len = param_2 + 0x17;
  send(*(SOCKET *)(in_ECX + 0xf8),(char *)(in_ECX + 0x16cc),len,0);
  iVar8 = 0;
  local_10 = 0;
  do {
    iVar4 = 0;
    if (0 < len) {
      do {
        if ((0x80 >> ((byte)iVar8 & 0x1f) & (int)((char *)(in_ECX + 0x16cc))[iVar4]) != 0) {
          *(char *)((int)&local_10 + iVar8) = *(char *)((int)&local_10 + iVar8) + '\x01';
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < len);
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 8);
  uVar5 = (uint)local_10._3_1_;
  uVar9 = (uint)(byte)local_10;
  uVar7 = (uint)local_10._2_1_;
  uVar10 = (uint)local_10._4_1_;
  uVar11 = (uint)local_10._5_1_;
  uVar6 = (uint)local_10._6_1_;
  bVar3 = local_10._7_1_;
  uVar1 = (uint)local_10;
  local_10 = (ulonglong)CONCAT14(local_10._7_1_,(uint)local_10);
  uVar2 = local_10;
  local_10._4_4_ = (uint)bVar3;
  *(uint *)(in_ECX + 0x44b0) =
       (uVar1 >> 8 & 0xff) * 0xd +
       (uVar5 | 0x5a) * 0x1f + local_10._4_4_ +
       (uVar11 | 0xc3) * 0x4f + uVar9 * 0xb + uVar7 * 0x15 + (uVar10 | 0xa5) * 0x35 + uVar6 + uVar11
       + uVar10 + uVar5 + 0x8089a2 | (local_10._4_4_ * 0x100 + uVar6) * 0x8000;
  local_10 = uVar2;
  __security_check_cookie(local_8 ^ (uint)&stack0xfffffffc);
  return;
}

