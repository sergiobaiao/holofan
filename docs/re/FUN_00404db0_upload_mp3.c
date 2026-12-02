
void FUN_00404db0(char *param_1,u_short param_2,char *param_3,int param_4)

{
  char *pcVar1;
  char cVar2;
  u_short uVar3;
  int iVar4;
  SOCKET SVar5;
  ulong uVar6;
  char *pcVar7;
  char *pcVar8;
  uint len;
  int iVar9;
  int in_ECX;
  __uint64 _Var10;
  CFile local_1c0 [20];
  int local_1ac;
  uint local_1a8;
  WSADATA local_1a4;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0040c30e;
  local_10 = ExceptionList;
  local_14 = DAT_00412014 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 1;
  iVar4 = WSAStartup(0x202,&local_1a4);
  if (iVar4 == 0) {
    SVar5 = socket(2,1,6);
    *(SOCKET *)(in_ECX + 0xf8) = SVar5;
    if (SVar5 != 0xffffffff) {
      ((sockaddr *)(in_ECX + 0xe8))->sa_family = 2;
      uVar3 = htons(param_2);
      *(u_short *)(in_ECX + 0xea) = uVar3;
      uVar6 = inet_addr(param_1);
      *(ulong *)(in_ECX + 0xec) = uVar6;
      Sleep(200);
      iVar4 = connect(*(SOCKET *)(in_ECX + 0xf8),(sockaddr *)(in_ECX + 0xe8),0x10);
      if (iVar4 != -1) {
        send(*(SOCKET *)(in_ECX + 0xf8),"B2DDDDEDC0EEBDF9E5B7",0x14,0);
        pcVar7 = ATL::CSimpleStringT<char,1>::GetBuffer
                           ((CSimpleStringT<char,1> *)&param_4,*(int *)(param_4 + -0xc));
        pcVar1 = pcVar7 + 1;
        do {
          cVar2 = *pcVar7;
          pcVar7 = pcVar7 + 1;
        } while (cVar2 != '\0');
        pcVar8 = ATL::CSimpleStringT<char,1>::GetBuffer
                           ((CSimpleStringT<char,1> *)&param_4,*(int *)(param_4 + -0xc));
        FUN_00408b70(pcVar8,(int)pcVar7 - (int)pcVar1);
        iVar4 = recv(*(SOCKET *)(in_ECX + 0xf8),(char *)(in_ECX + 0x3efc),0x5b4,0);
        *(int *)(in_ECX + 0xfc) = iVar4;
        if ((0 < iVar4) && (cVar2 = FUN_00404cd0((char *)(in_ECX + 0x3efc)), cVar2 == '\0')) {
          CFile::CFile(local_1c0);
          local_8 = CONCAT31(local_8._1_3_,2);
          CFile::Open(local_1c0,param_3,2,(CFileException *)0x0);
          _Var10 = CFile::GetLength(local_1c0);
          *(int *)(in_ECX + 0x44c8) = (int)_Var10;
          *(int *)(in_ECX + 0x45a4) = (int)_Var10;
          local_1a8 = 0;
          len = CFile::Read(local_1c0,&DAT_00412648,0x3c000);
          if (0 < (int)len) {
            local_1ac = 0;
            do {
              if ((int)len < 0x3c000) {
                send(*(SOCKET *)(in_ECX + 0xf8),&DAT_00412648,len,0);
                break;
              }
              iVar4 = 0;
              do {
                iVar9 = send(*(SOCKET *)(in_ECX + 0xf8),&DAT_00412648 + iVar4,0x3c000 - iVar4,0);
                if (iVar9 < 0) {
                  closesocket(*(SOCKET *)(in_ECX + 0xf8));
                  CFile::Close(local_1c0);
                  CFile::~CFile(local_1c0);
                  goto LAB_0040507d;
                }
                iVar4 = iVar4 + iVar9;
              } while (iVar4 < 0x3c000);
              local_1a8 = local_1a8 + 1;
              local_1ac = local_1ac + 0x3c000;
              if ((local_1a8 & 3) == 0) {
                *(int *)(in_ECX + 0x45a0) = local_1ac;
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &stack0xfffffe28,(char *)0x0);
                FUN_00409ec0(0x15b3);
              }
              len = CFile::Read(local_1c0,&DAT_00412648,0x3c000);
            } while (0 < (int)len);
          }
          send(*(SOCKET *)(in_ECX + 0xf8),"B2DDDDEDC0EEBDF9E5B7",0x14,0);
          closesocket(*(SOCKET *)(in_ECX + 0xf8));
          CFile::Close(local_1c0);
          CFile::~CFile(local_1c0);
          goto LAB_0040507d;
        }
      }
      closesocket(*(SOCKET *)(in_ECX + 0xf8));
    }
  }
LAB_0040507d:
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&param_3);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&param_4);
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}

