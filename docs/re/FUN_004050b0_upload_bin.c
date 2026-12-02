
void FUN_004050b0(char *param_1,u_short param_2,char *param_3)

{
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *this;
  char cVar1;
  u_short uVar2;
  int iVar3;
  SOCKET SVar4;
  ulong uVar5;
  char *pcVar6;
  uint len;
  int iVar7;
  CWnd *in_ECX;
  __uint64 _Var8;
  CFile local_1e4 [20];
  undefined1 *local_1d0;
  CFile local_1cc [20];
  uint local_1b8;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_1b4 [4];
  char *local_1b0;
  char local_1a9;
  int local_1a8;
  WSADATA local_1a4;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined1 local_8;
  undefined3 uStack_7;
  
  puStack_c = &LAB_0040c3ee;
  local_10 = ExceptionList;
  local_14 = DAT_00412014 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_8 = 1;
  uStack_7 = 0;
  iVar3 = WSAStartup(0x202,&local_1a4);
  if (iVar3 != 0) goto LAB_0040516f;
  SVar4 = socket(2,1,6);
  *(SOCKET *)(in_ECX + 0xf8) = SVar4;
  if (SVar4 == 0xffffffff) goto LAB_0040516f;
  ((sockaddr *)(in_ECX + 0xe8))->sa_family = 2;
  uVar2 = htons(param_2);
  *(u_short *)(in_ECX + 0xea) = uVar2;
  uVar5 = inet_addr(param_1);
  *(ulong *)(in_ECX + 0xec) = uVar5;
  Sleep(200);
  iVar3 = connect(*(SOCKET *)(in_ECX + 0xf8),(sockaddr *)(in_ECX + 0xe8),0x10);
  if (iVar3 == -1) {
    closesocket(*(SOCKET *)(in_ECX + 0xf8));
    goto LAB_0040516f;
  }
  send(*(SOCKET *)(in_ECX + 0xf8),"B2DDDDEDC0EEBDF9E5B7",0x14,0);
  this = (CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)(in_ECX + 0x44c0);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
            (this,(CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
                  &stack0x00000010);
  iVar3 = ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Find
                    ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&param_3,
                     ".BIN",0);
  if (iVar3 < 0) {
    *(undefined4 *)(in_ECX + 0x1c84) = 0;
  }
  else {
    *(undefined4 *)(in_ECX + 0x1c84) = 1;
  }
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1b0,
             (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)&param_3);
  local_8 = 2;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1b0,"BIN","mp3"
            );
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            (local_1b4,
             (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)this);
  local_8 = 3;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace(local_1b4,"BIN","mp3")
  ;
  CFile::CFile(local_1cc);
  local_8 = 4;
  iVar3 = CFile::Open(local_1cc,param_3,2,(CFileException *)0x0);
  if (iVar3 == 0) {
    closesocket(*(SOCKET *)(in_ECX + 0xf8));
  }
  else {
    _Var8 = CFile::GetLength(local_1cc);
    *(int *)(in_ECX + 0x44c8) = (int)_Var8;
    *(int *)(in_ECX + 0x45a4) = (int)_Var8;
    pcVar6 = ATL::CSimpleStringT<char,1>::GetBuffer
                       ((CSimpleStringT<char,1> *)this,*(int *)(*(int *)this + -0xc));
    do {
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
    } while (cVar1 != '\0');
    pcVar6 = ATL::CSimpleStringT<char,1>::GetBuffer
                       ((CSimpleStringT<char,1> *)(in_ECX + 0x44c0),
                        *(int *)(*(int *)(in_ECX + 0x44c0) + -0xc));
    FUN_00408b70(pcVar6);
    iVar3 = recv(*(SOCKET *)(in_ECX + 0xf8),(char *)(in_ECX + 0x3efc),0x5b4,0);
    *(int *)(in_ECX + 0xfc) = iVar3;
    if (iVar3 < 1) {
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)(in_ECX + 0x44c0),
                 "");
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
      CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8,
                 (char *)0x0);
      local_8 = 0x1c;
LAB_00405943:
      *(undefined4 *)(in_ECX + 0x4598) = 0x1539;
      FUN_0040a140();
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),1,"         ")
      ;
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),4," ");
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),5," ");
      *(undefined4 *)(in_ECX + 0x4598) = 0x522;
      *(undefined4 *)(in_ECX + 0x459c) = 9999;
      local_8 = 4;
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
      ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8);
      closesocket(*(SOCKET *)(in_ECX + 0xf8));
      CFile::Close(local_1cc);
    }
    else {
      local_1a9 = FUN_00404cd0();
      if (local_1a9 < '\0') {
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                  ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                   (in_ECX + 0x44c0),"");
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
        CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                  ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8,
                   (char *)0x0);
        local_8 = 5;
      }
      else {
        if (local_1a9 < '\x01') {
          local_1b8 = 0;
          len = CFile::Read(local_1cc,&DAT_00412648,0x3c000);
          if (0 < (int)len) {
            local_1a8 = 0;
            do {
              if ((int)len < 0x3c000) {
                send(*(SOCKET *)(in_ECX + 0xf8),&DAT_00412648,len,0);
                break;
              }
              iVar3 = 0;
              do {
                iVar7 = send(*(SOCKET *)(in_ECX + 0xf8),&DAT_00412648 + iVar3,0x3c000 - iVar3,0);
                if (iVar7 < 1) {
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             (in_ECX + 0x44c0),"");
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_1a8,(char *)0x0);
                  local_8 = 0xb;
                  goto LAB_00405943;
                }
                iVar3 = iVar3 + iVar7;
              } while (iVar3 < 0x3c000);
              if (*(int *)(in_ECX + 0x1c88) != 0) {
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           (in_ECX + 0x44c0),"");
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &local_1a8,(char *)0x0);
                local_8 = 0xe;
                *(undefined4 *)(in_ECX + 0x4598) = 0x1539;
                FUN_0040a140();
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),1,"         ");
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),4," ");
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),5," ");
                *(undefined4 *)(in_ECX + 0x4598) = 0x522;
                *(undefined4 *)(in_ECX + 0x459c) = 9999;
                local_8 = 4;
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &local_1a8);
                closesocket(*(SOCKET *)(in_ECX + 0xf8));
                CFile::Close(local_1cc);
                *(undefined4 *)(in_ECX + 0x1c88) = 0;
                goto LAB_004059f6;
              }
              local_1b8 = local_1b8 + 1;
              local_1a8 = local_1a8 + 0x3c000;
              if ((local_1b8 & 3) == 0) {
                *(int *)(in_ECX + 0x45a0) = local_1a8;
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &stack0xfffffe08,(char *)0x0);
                FUN_00409ec0();
              }
              len = CFile::Read(local_1cc,&DAT_00412648,0x3c000);
            } while (0 < (int)len);
          }
          send(*(SOCKET *)(in_ECX + 0xf8),"B2DDDDEDC0EEBDF9E5B7",0x14,0);
          closesocket(*(SOCKET *)(in_ECX + 0xf8));
          CFile::Close(local_1cc);
          if ((*(int *)(in_ECX + 0x44b8) != 0) && (*(int *)(in_ECX + 0x1c84) != 0)) {
            CFile::CFile(local_1e4);
            local_8 = 0x11;
            iVar3 = CFile::Open(local_1e4,local_1b0,2,(CFileException *)0x0);
            if (iVar3 != 0) {
              *(undefined4 *)(in_ECX + 0x1c90) = 1;
              CFile::Close(local_1e4);
              CWnd::SetDlgItemTextA(in_ECX,0x3f6,&DAT_0040e264);
              local_1d0 = &stack0xfffffe08;
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
              CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &stack0xfffffe08,
                         (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_>
                          *)local_1b4);
              local_8 = 0x12;
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
              CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &stack0xfffffe04,
                         (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_>
                          *)&local_1b0);
              local_8 = 0x11;
              iVar3 = FUN_00404db0(*(undefined4 *)(in_ECX + 0x100),*(undefined4 *)(in_ECX + 0x108));
              *(undefined4 *)(in_ECX + 0x1c90) = 0;
              if (iVar3 == 0) {
                CWnd::SetDlgItemTextA(in_ECX,0x3f6,&DAT_0040e27c);
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           (in_ECX + 0x44c0),"");
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &local_1a8,(char *)0x0);
                local_8 = 0x16;
                *(undefined4 *)(in_ECX + 0x4598) = 9999;
                FUN_0040a140();
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),1,"         ");
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),4," ");
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),5," ");
                *(undefined4 *)(in_ECX + 0x4598) = 0x522;
                *(undefined4 *)(in_ECX + 0x459c) = 9999;
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &local_1a8);
                CFile::~CFile(local_1e4);
              }
              else {
                CWnd::SetDlgItemTextA(in_ECX,0x3f6,&DAT_0040e270);
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           (in_ECX + 0x44c0),"");
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &local_1a8,(char *)0x0);
                local_8 = 0x13;
                *(undefined4 *)(in_ECX + 0x4598) = 9999;
                FUN_0040a140();
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),1,"         ");
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),4," ");
                CListCtrl::SetItemText
                          ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),5," ");
                *(undefined4 *)(in_ECX + 0x4598) = 0x522;
                *(undefined4 *)(in_ECX + 0x459c) = 9999;
                ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                          ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                           &local_1a8);
                CFile::~CFile(local_1e4);
              }
              goto LAB_004059f6;
            }
            local_8 = 4;
            CFile::~CFile(local_1e4);
          }
          ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                    ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                     (in_ECX + 0x44c0),"");
          ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
          CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                    ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8,
                     (char *)0x0);
          local_8 = 0x19;
          *(undefined4 *)(in_ECX + 0x4598) = 9999;
          FUN_0040a140();
          CListCtrl::SetItemText
                    ((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),1,"         ");
          CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),4," ");
          CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),5," ");
          *(undefined4 *)(in_ECX + 0x4598) = 0x522;
          *(undefined4 *)(in_ECX + 0x459c) = 9999;
          ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
          ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                    ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8);
          goto LAB_004059f6;
        }
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                  ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                   (in_ECX + 0x44c0),"");
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
        CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                  ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8,
                   (char *)0x0);
        local_8 = 8;
      }
      *(undefined4 *)(in_ECX + 0x4598) = 0x1539;
      FUN_0040a140();
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),1,"         ")
      ;
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),4," ");
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),*(int *)(in_ECX + 0x459c),5," ");
      *(undefined4 *)(in_ECX + 0x4598) = 0x522;
      *(undefined4 *)(in_ECX + 0x459c) = 9999;
      local_8 = 4;
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
      ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1a8);
      closesocket(*(SOCKET *)(in_ECX + 0xf8));
      CFile::Close(local_1cc);
    }
  }
LAB_004059f6:
  CFile::~CFile(local_1cc);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_1b4);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_1b0);
LAB_0040516f:
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&param_3);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&stack0x00000010);
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}

