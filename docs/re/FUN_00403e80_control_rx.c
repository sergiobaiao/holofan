
/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */

void FUN_00403e80(void)

{
  CWnd CVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  char *_Src;
  undefined4 *puVar5;
  CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *pCVar6;
  errno_t eVar7;
  CWnd *pCVar8;
  CWnd *in_ECX;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *this;
  int iVar9;
  uint uVar10;
  size_t sVar11;
  int iVar12;
  CListCtrl *pCVar13;
  __time64_t _Var14;
  uint auStackY_176e [337];
  undefined4 uStackY_1228;
  undefined **local_11fc [52];
  char local_112c;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_1128 [4];
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_1124 [4];
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_1120 [4];
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_111c [4];
  undefined4 local_1118;
  undefined4 local_1114;
  undefined4 local_1110;
  size_t local_110c;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_1108 [4];
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_1104 [4];
  undefined4 local_1100;
  undefined4 uStack_10fc;
  undefined4 uStack_10f8;
  undefined4 uStack_10f4;
  undefined8 local_10f0;
  CWnd *local_10e8;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_10e4 [4];
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_10e0 [4];
  int local_10dc;
  undefined4 local_10d8;
  int local_10d4;
  int local_10d0;
  uint local_10cc;
  int local_10c8;
  char *local_10c4;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_10c0 [4];
  char local_10bc;
  char local_10bb;
  undefined1 local_10ba;
  int local_10b8;
  uint local_10b4;
  size_t local_10b0;
  uint local_10ac;
  char local_10a5;
  char *local_10a4;
  char *local_10a0;
  tm local_109c;
  char local_1078 [12];
  char local_106c;
  char local_106b;
  char local_106a;
  char local_1069;
  char local_1068 [4080];
  undefined1 local_78;
  undefined1 local_77;
  undefined1 local_76 [98];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0040c2c1;
  local_10 = ExceptionList;
  local_14 = DAT_00412014 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  uVar10 = 0;
  local_10b4 = 0;
  local_10ac = 0;
  if (*(int *)(in_ECX + 0x1c80) == 0) {
    if (*(int *)(in_ECX + 0x10c) != 1) {
      *(undefined4 *)(in_ECX + 0x10c) = 1;
      *(undefined4 *)(in_ECX + 0x110) = 0;
      SendMessageA(*(HWND *)(in_ECX + 0x4510),0x1009,0,0);
      FUN_00409010();
      CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),0,2,"XX");
      CListCtrl::SetItemText
                ((CListCtrl *)(in_ECX + 0x44f0),0,3,"Trying to connect to the network of device...")
      ;
    }
  }
  else {
    local_10e8 = in_ECX;
    local_10b0 = recv(*(SOCKET *)(in_ECX + 0xe4),local_1078,0x1000,0);
    while (0 < (int)local_10b0) {
      iVar3 = strncmp(local_1078,"C0EEB7C9BAA3",0xc);
      if (iVar3 == 0) {
        iVar3 = strncmp(local_1078 + (local_10b0 - 0xc),"C0EEBDF9E5B7",0xc);
        if ((iVar3 == 0) &&
           (local_10b8 = (local_106c * 0x13 + (int)local_106b) * 0x11 + (int)local_106a,
           local_10b8 == local_10b0 + 0x6da)) {
          if (local_1069 == 'r') {
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_10c0);
            local_8 = 0;
            if (local_10b8 == 0x6f6) {
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                        (local_10c0,"123456789");
            }
            else {
              pCVar8 = in_ECX + 0x1c98;
              *(undefined4 *)pCVar8 = 0;
              *(undefined4 *)(in_ECX + 0x1c9c) = 0;
              *(undefined4 *)(in_ECX + 0x1ca0) = 0;
              *(undefined4 *)(in_ECX + 0x1ca4) = 0;
              *(undefined4 *)(in_ECX + 0x1ca8) = 0;
              *(undefined4 *)(in_ECX + 0x1cac) = 0;
              *(undefined4 *)(in_ECX + 0x1cb0) = 0;
              *(undefined4 *)(in_ECX + 0x1cb4) = 0;
              memcpy(pCVar8,local_1068,local_10b8 - 0x6f6);
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                        (local_10c0,(char *)pCVar8);
              uVar10 = local_10ac;
            }
            CDialogEx::CDialogEx((CDialogEx *)local_11fc,0x8c,(CWnd *)0x0);
            local_11fc[0] = Lifeihai_Password_Dialog::vftable;
            local_112c = '\0';
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_1128);
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_1124);
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_1120);
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_111c);
            local_1118 = 0;
            local_1114 = 0;
            local_1110 = 0;
            local_8._0_1_ = 1;
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                      (local_10e0,
                       (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
                       local_10c0);
            local_8._0_1_ = 2;
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                      (local_1128,
                       (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
                       local_10e0);
            local_8._0_1_ = 1;
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_10e0);
            CDialog::DoModal((CDialog *)local_11fc);
            if (local_112c != '\0') {
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
              CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10d4,
                         (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_>
                          *)local_1124);
              local_8._0_1_ = 3;
              local_10b0 = *(size_t *)(local_10d4 + -0xc);
              pcVar4 = ATL::CSimpleStringT<char,1>::GetBuffer
                                 ((CSimpleStringT<char,1> *)&local_10d4,local_10b0);
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
              CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10d0,
                         (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_>
                          *)local_1120);
              local_10ac = uVar10 | 6;
              local_8._0_1_ = 4;
              local_10b4 = *(size_t *)(local_10d0 + -0xc);
              _Src = ATL::CSimpleStringT<char,1>::GetBuffer
                               ((CSimpleStringT<char,1> *)&local_10d0,local_10b4);
              local_78 = 0x73;
              local_77 = (undefined1)local_10b0;
              memcpy(local_76,pcVar4,local_10b0);
              memcpy(local_76 + local_10b0,_Src,local_10b4);
              in_ECX = local_10e8;
              FUN_00408a80();
              AfxMessageBox("The config of WIFI has been modified successfully. Please reconnect the device to WIFI"
                            ,0,0);
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
              ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10d0);
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
              ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10d4);
            }
            FUN_0040a6e0();
            this = local_10c0;
          }
          else {
            if (local_1069 != 'i') {
              if (local_1069 == 'v') {
                AfxMessageBox("This product is a low quality counterfeit, it is suggested to contact the seller to return the goods, you can contact 18825861692(WeChat same number), we will provide you with better quality products at a lower price!"
                              ,0,0);
              }
              goto LAB_00404a11;
            }
            if ((*(int *)(in_ECX + 0x1c8c) == 0) &&
               (*(int *)(in_ECX + 0x114) == local_10b8 + -0x6f6)) {
              iVar3 = strncmp(local_1068,(char *)(in_ECX + 0x118),local_10b8 - 0x6f6);
              if (iVar3 != 0) goto LAB_0040422b;
            }
            else {
LAB_0040422b:
              *(int *)(in_ECX + 0x114) = local_10b8 + -0x6f6;
              memset(in_ECX + 0x118,0,0x1000);
              memcpy(in_ECX + 0x118,local_1068,local_10b8 - 0x6f6);
              local_10ba = 0;
              sVar11 = 0;
              local_10dc = local_10b8 + -0x706;
              local_10b0 = 0;
              iVar3 = 0;
              if (0 < local_10b8 + -0x706) {
                do {
                  CVar1 = in_ECX[iVar3 + 0x118];
                  local_10c8 = iVar3 + 1;
                  memset(&local_78,0,100);
                  memcpy(&local_78,in_ECX + local_10c8 + 0x118,(int)(char)CVar1);
                  sVar11 = local_10b0;
                  local_10c8 = local_10c8 + (char)CVar1;
                  if (local_10b0 == *(size_t *)(in_ECX + 0x10c)) {
                    FUN_00409010();
                    *(int *)(in_ECX + 0x10c) = *(int *)(in_ECX + 0x10c) + 1;
                  }
                  FUN_00402320();
                  local_110c = sVar11 + 1;
                  local_8 = 5;
                  local_10bc = (char)((int)local_110c / 10) + '0';
                  local_10bb = (char)((int)local_110c % 10) + '0';
                  CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),sVar11,1,"    ");
                  local_8._0_1_ = 6;
                  puVar5 = (undefined4 *)
                           ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                           CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_10e4)
                  ;
                  local_10cc = local_10ac | 0x10;
                  local_10b4 = local_10cc;
                  local_10ac = local_10cc;
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                            (local_10e4,&local_10bc);
                  sVar11 = local_10b0;
                  CListCtrl::SetItemText
                            ((CListCtrl *)(in_ECX + 0x44f0),local_10b0,2,(char *)*puVar5);
                  local_10ac = local_10ac & 0xffffffef;
                  local_8._0_1_ = 5;
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_10e4);
                  CListCtrl::SetItemText((CListCtrl *)(in_ECX + 0x44f0),sVar11,3,local_10c4);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Left
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             (in_ECX + 0x44c0),(int)&local_10a4);
                  local_8 = CONCAT31(local_8._1_3_,7);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4," ",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,"+",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,",",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,".",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,";",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,"=",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,"[",(char *)0x0);
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4,"]",(char *)0x0);
                  cVar2 = 'a';
                  local_10d8 = CONCAT31(local_10d8._1_3_,0x61);
                  do {
                    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                               &local_10a4,(char)local_10d8,cVar2 + -0x20);
                    cVar2 = (char)local_10d8 + '\x01';
                    local_10d8 = CONCAT31(local_10d8._1_3_,cVar2);
                  } while (cVar2 < '{');
                  if (8 < *(int *)(local_10a4 + -0xc)) {
                    pCVar6 = (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_>
                              *)ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                                Left((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                                      *)&local_10a4,(int)local_1104);
                    local_8._0_1_ = 8;
                    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                               &local_10a4,pCVar6);
                    local_8 = CONCAT31(local_8._1_3_,7);
                    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_1104);
                  }
                  puVar5 = (undefined4 *)
                           ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Left
                                     ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                                       *)(in_ECX + 0x44c0),(int)local_1108);
                  local_8 = CONCAT31(local_8._1_3_,9);
                  local_10b4 = local_10ac | 1;
                  iVar3 = ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                          CompareNoCase((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                                         *)&local_10c4,(char *)*puVar5);
                  if (iVar3 == 0) {
LAB_0040454f:
                    local_10a5 = '\x01';
                  }
                  else {
                    iVar3 = ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                            CompareNoCase((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                                           *)&local_10c4,local_10a4);
                    local_10a5 = '\0';
                    if (iVar3 == 0) goto LAB_0040454f;
                  }
                  local_10ac = local_10cc & 0xffffffee;
                  local_8 = 7;
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_1108);
                  if (local_10a5 != '\0') {
                    *(undefined4 *)(in_ECX + 0x45a0) = 0;
                    if (*(int *)(in_ECX + 0x1c90) == 0) {
                      if (*(int *)(in_ECX + 0x1c84) == 0) {
                        pcVar4 = &DAT_0040ddf4;
                      }
                      else {
                        pcVar4 = &DAT_0040dde8;
                      }
                    }
                    else {
                      pcVar4 = &DAT_0040dddc;
                    }
                    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                    CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                               &stack0xffffedf4,pcVar4);
                    FUN_00409ec0();
                  }
                  sVar11 = local_110c;
                  local_10b0 = local_110c;
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10a4);
                  local_8 = 0xffffffff;
                  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
                  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                             &local_10c4);
                  iVar3 = local_10c8;
                } while (local_10c8 < local_10dc);
              }
              local_10b4 = *(uint *)(in_ECX + 0x10c);
              if ((int)sVar11 < (int)local_10b4) {
                do {
                  SendMessageA(*(HWND *)(in_ECX + 0x4510),0x1008,local_10b4 - 1,0);
                  local_10b4 = local_10b4 - 1;
                } while ((int)sVar11 < (int)local_10b4);
                *(size_t *)(in_ECX + 0x10c) = sVar11;
              }
            }
            local_1100 = *(uint *)((int)auStackY_176e + local_10b8);
            uStack_10fc = *(uint *)((int)auStackY_176e + local_10b8 + 4);
            uStack_10f8 = *(undefined4 *)((int)auStackY_176e + local_10b8 + 8);
            uStack_10f4 = *(undefined4 *)((int)auStackY_176e + local_10b8 + 0xc);
            if (*(int *)(in_ECX + 0x1c8c) == 0) {
              uVar10 = local_1100 & 0xff;
              pCVar13 = (CListCtrl *)(in_ECX + 0x44f0);
              *(uint *)(in_ECX + 0x4590) = uVar10;
              if (uVar10 < 100) {
                if (uVar10 != *(uint *)(in_ECX + 0x459c)) {
                  FUN_0040a140();
                  uVar10 = *(uint *)(in_ECX + 0x4590);
                }
                if (uVar10 == *(uint *)(in_ECX + 0x458c)) {
                  CListCtrl::SetItemText(pCVar13,uVar10,4,"");
                  CListCtrl::SetItemText(pCVar13,*(int *)(in_ECX + 0x4590),5,"");
                  uVar10 = *(uint *)(in_ECX + 0x4590);
                  *(undefined4 *)(in_ECX + 0x458c) = 0x1471;
                }
                CListCtrl::SetItemText(pCVar13,uVar10,1,"Playing");
                if (*(int *)(in_ECX + 0x4594) != *(int *)(in_ECX + 0x4590)) {
                  CListCtrl::SetItemText(pCVar13,*(int *)(in_ECX + 0x4594),1,"");
                  if (*(int *)(in_ECX + 0x4594) != *(int *)(in_ECX + 0x459c)) {
                    FUN_0040a140();
                    CListCtrl::SetItemText(pCVar13,*(int *)(in_ECX + 0x4594),4,"");
                    CListCtrl::SetItemText(pCVar13,*(int *)(in_ECX + 0x4594),5,"");
                  }
                }
                *(undefined4 *)(in_ECX + 0x4594) = *(undefined4 *)(in_ECX + 0x4590);
              }
            }
            if (in_ECX[0x3dc8] != local_1100._1_1_) {
              in_ECX[0x3dc8] = local_1100._1_1_;
              FUN_00402b60();
              AfxMessageBox("The selected device type does not match the connected device type and has been switched to the connected device type."
                            ,0,0);
            }
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_10a0)
            ;
            local_8 = 10;
            switch(local_1100 >> 8 & 0xff) {
            case 0:
              pcVar4 = "45cm-F4(17.7 inch)";
              break;
            case 1:
              pcVar4 = "65cm-F4(25.6 inch)";
              break;
            case 2:
              pcVar4 = "85cm-F4(33.5 inch)";
              break;
            case 3:
              pcVar4 = "85cm-F6(33.5 inch)";
              break;
            case 4:
              pcVar4 = "115cm-F6(45.3 inch)";
              break;
            case 5:
              pcVar4 = "56cm-F4(22 inch)";
              break;
            case 6:
              pcVar4 = "18cm-F2(7.1 inch)";
              break;
            case 7:
              pcVar4 = "52cm-F4(20.5 inch)";
              break;
            case 8:
              pcVar4 = "30cm-F2(11.8 inch)";
              break;
            case 9:
              pcVar4 = "100cm-F6(39.4 inch)";
              break;
            case 10:
              pcVar4 = "80cm-F4(31.5 inch)";
              break;
            case 0xb:
              pcVar4 = "14cm-ND(5.6 inch)";
              break;
            case 0xc:
              pcVar4 = "42cm-F2(16.5 inch)";
              break;
            case 0xd:
              pcVar4 = "32cm-F2(12.6 inch)";
              break;
            case 0xe:
              pcVar4 = "70cm-F6(27.1 inch)";
              break;
            case 0xf:
              pcVar4 = "28cm-F2(11.0 inch)";
              break;
            case 0x10:
              pcVar4 = "14cm-SD(5.6 inch)";
              break;
            case 0x11:
              pcVar4 = "65cm-HD(25.6 inch)";
              break;
            case 0x12:
              pcVar4 = "10cm-SD(4.0 inch)";
              break;
            case 0x13:
              pcVar4 = "10cm-ND(4.0 inch)";
              break;
            case 0x14:
              pcVar4 = "60cm-F6(23.6 inch)";
              break;
            default:
              pcVar4 = "3D Circle";
            }
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_10a0,
                       pcVar4);
            if (local_1100._2_1_ == '\0') {
              pcVar4 = " ";
            }
            else {
              pcVar4 = " Audio version ";
            }
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_10a0,
                       pcVar4);
            if (local_1100._3_1_ == '\0') {
              if ((uStack_10fc & 0xff) == 0) {
                pcVar4 = "Brightness: high ";
              }
              else if ((uStack_10fc & 0xff) == 1) {
                pcVar4 = "Brightness: medium ";
              }
              else {
                pcVar4 = "Brightness: low ";
              }
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10a0,pcVar4);
              if (uStack_10fc._1_1_ == '\0') {
                pcVar4 = "single loop ";
              }
              else {
                pcVar4 = "list loop ";
              }
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10a0,pcVar4);
              if (uStack_10fc._2_1_ == '\0') {
                pcVar4 = "playing ";
              }
              else {
                pcVar4 = "paused ";
              }
              ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                        ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)
                         &local_10a0,pcVar4);
              if (uStack_10fc._3_1_ == '\0') {
                in_ECX[0x44d8] = (CWnd)0x0;
                pcVar4 = "                   ";
              }
              else {
                in_ECX[0x44d8] = (CWnd)0x1;
                _Var14 = _time64((__time64_t *)0x0);
                local_10f0 = _Var14;
                eVar7 = _localtime64_s(&local_109c,&local_10f0);
                iVar3 = -1;
                if (eVar7 == 0) {
                  iVar3 = local_109c.tm_hour;
                }
                eVar7 = _localtime64_s(&local_109c,&local_10f0);
                iVar12 = -1;
                if (eVar7 == 0) {
                  iVar12 = local_109c.tm_min;
                }
                uStackY_1228 = 0x404974;
                eVar7 = _localtime64_s(&local_109c,&local_10f0);
                in_ECX = local_10e8;
                iVar9 = -1;
                if (eVar7 == 0) {
                  iVar9 = local_109c.tm_sec;
                }
                local_10e8[0x44df] = (CWnd)0x62;
                *(int *)(local_10e8 + 0x44e0) = iVar9 + (iVar12 + iVar3 * 0x3c) * 0x3c;
                local_10e8[0x44e3] = (CWnd)0x0;
                FUN_00408a80();
                pcVar4 = "Clock version       ";
              }
            }
            else {
              pcVar4 = " Sleeping                                                                ";
            }
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_10a0,
                       pcVar4);
            pcVar4 = local_10a0;
            pCVar8 = CWnd::GetDlgItem(in_ECX,-1);
            CWnd::SetWindowTextA(pCVar8,pcVar4);
            this = (CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_10a0;
          }
          local_8 = 0xffffffff;
          ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
          ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(this);
          uVar10 = local_10ac;
        }
      }
LAB_00404a11:
      local_10b0 = recv(*(SOCKET *)(in_ECX + 0xe4),local_1078,0x1000,0);
    }
    closesocket(*(SOCKET *)(in_ECX + 0xe4));
    *(undefined4 *)(in_ECX + 0x1c80) = 0;
    CWnd::SetDlgItemTextA(in_ECX,0x3e9,"Unconnected");
    *(undefined4 *)(in_ECX + 0x114) = 0;
    memset(in_ECX + 0x118,0,0x1000);
    pcVar4 = "Filed to get device config";
    pCVar8 = CWnd::GetDlgItem(in_ECX,-1);
    CWnd::SetWindowTextA(pCVar8,pcVar4);
    *(undefined4 *)(in_ECX + 0x10c) = 1;
    *(undefined4 *)(in_ECX + 0x110) = 0;
    SendMessageA(*(HWND *)(in_ECX + 0x4510),0x1009,0,0);
    local_10dc = *(int *)(in_ECX + 0x10c);
    iVar3 = 0;
    pCVar13 = (CListCtrl *)(in_ECX + 0x44f0);
    if (0 < local_10dc) {
      do {
        uStackY_1228 = 0x404af8;
        CListCtrl::InsertItem(pCVar13,1,iVar3,"",0,0,0,0);
        iVar3 = iVar3 + 1;
      } while (iVar3 < local_10dc);
    }
    CListCtrl::SetItemText(pCVar13,0,2,"XX");
    CListCtrl::SetItemText(pCVar13,0,3,"Trying to connect to the network of device...");
    AfxMessageBox("Lost connection!",0,0);
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}

