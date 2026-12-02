
void FUN_00405a20(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  tagOFNA *ptVar2;
  int iVar3;
  CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *pCVar4;
  CWnd *in_ECX;
  char *pcVar5;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_30c [7];
  char local_305;
  char *local_304;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_300 [4];
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_2fc [4];
  int local_2f8;
  CFileDialog local_2f4 [736];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0040c474;
  local_10 = ExceptionList;
  local_14 = DAT_00412014 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  if (*(int *)(in_ECX + 0x1c80) == 0) {
    CWnd::SetDlgItemTextA(in_ECX,0x3f6,"Uplode file(s)");
    *(undefined4 *)(in_ECX + 0x1c8c) = 0;
    AfxMessageBox("Not connected to the device network,unable to upload!",0,0);
    goto LAB_00405cc2;
  }
  CFileDialog::CFileDialog
            (local_2f4,1,(char *)0x0,(char *)0x0,0x1a04,
             "The file to be uploaded(*.BIN)|*.BIN|All files(*.*)|*.*|",(CWnd *)0x0,0,1);
  local_8 = 0;
  ptVar2 = CFileDialog::GetOFN(local_2f4);
  *(char **)(ptVar2 + 0x30) = "Please select the file to be uploaded!";
  iVar3 = CFileDialog::DoModal(local_2f4);
  if (iVar3 == 1) {
    CWnd::SetDlgItemTextA(in_ECX,0x3f6,"Cancle uploding");
    CFileDialog::GetFolderPath(local_2f4);
    local_8._0_1_ = 1;
    FUN_00409ca0();
    local_8._0_1_ = 3;
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_30c);
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_304,"\\\\",
               "\\");
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_300);
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_2fc);
    local_8 = CONCAT31(local_8._1_3_,5);
    ptVar2 = CFileDialog::GetOFN(local_2f4);
    local_2f8 = *(int *)(ptVar2 + 0x1c);
    cVar1 = local_305;
    do {
      if (local_2f8 == 0) goto LAB_00405d56;
      pCVar4 = (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
               CFileDialog::GetNextPathName(local_2f4,(__POSITION **)local_30c);
      local_8._0_1_ = 6;
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                (local_300,pCVar4);
      local_8._0_1_ = 5;
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
      ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_30c);
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
                (local_2fc,
                 (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
                 local_300);
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                (local_2fc,local_304,"");
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
      CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&stack0xfffffcd0,
                 (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
                 local_2fc);
      local_8._0_1_ = 7;
      ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
      CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&stack0xfffffccc,
                 (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
                 local_300);
      local_8 = CONCAT31(local_8._1_3_,5);
      cVar1 = FUN_004050b0(param_1,param_2);
    } while (cVar1 == '\0');
    CWnd::SetDlgItemTextA(in_ECX,0x3f6,"Uplode file(s)");
    *(undefined4 *)(in_ECX + 0x1c8c) = 0;
    if (cVar1 == -4) {
      pcVar5 = "Failed to open the file!";
LAB_00405c7e:
      AfxMessageBox(pcVar5,0,0);
    }
    else {
      if (cVar1 == -3) {
        pcVar5 = "Cancle uploding!";
        goto LAB_00405c7e;
      }
      if (cVar1 == -2) {
        pcVar5 = "Failed to connect to the device network!";
        goto LAB_00405c7e;
      }
      if (cVar1 == -5) {
        pcVar5 = "Network disconnected, failed to upload the file!";
        goto LAB_00405c7e;
      }
      if (cVar1 == -1) {
        pcVar5 = "Illegal device!";
        goto LAB_00405c7e;
      }
      if (cVar1 == '\x01') {
        pcVar5 = "SD card error!";
        goto LAB_00405c7e;
      }
      if (cVar1 == '\x02') {
        pcVar5 = "Other device is uploading, please try again later!";
        goto LAB_00405c7e;
      }
      if (cVar1 == '\x04') {
        pcVar5 = "All rights reserved!";
        goto LAB_00405c7e;
      }
      AfxMessageBox("System busy, please try again later!",0,0);
LAB_00405d56:
      local_2f8 = 0;
      if (cVar1 == '\0') {
        CWnd::SetDlgItemTextA(in_ECX,0x3f6,"Uplode file(s)");
        *(undefined4 *)(in_ECX + 0x1c8c) = 0;
        AfxMessageBox("All selected files have been uploaded.",0,0);
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
        ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_2fc);
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
        ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_300);
        ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
        ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                  ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_304);
        goto LAB_00405cb4;
      }
    }
    local_2f8 = 0;
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_2fc);
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_300);
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_304);
  }
  else {
    CWnd::SetDlgItemTextA(in_ECX,0x3f6,"Uplode file(s)");
    *(undefined4 *)(in_ECX + 0x1c8c) = 0;
  }
LAB_00405cb4:
  CFileDialog::~CFileDialog(local_2f4);
LAB_00405cc2:
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}

