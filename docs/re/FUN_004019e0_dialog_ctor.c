
void FUN_004019e0(void)

{
  HINSTANCE__ *hInstance;
  HICON pHVar1;
  CDialogEx *in_ECX;
  LPCWSTR lpIconName;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0040c0de;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  CDialogEx::CDialogEx(in_ECX,0x66,(CWnd *)0x0);
  local_8 = 0;
  *(undefined ***)in_ECX = CLIFEIHAIDlg::vftable;
  *(char **)(in_ECX + 0x100) = "192.168.4.1";
  *(undefined4 *)(in_ECX + 0x104) = 0x4f60;
  *(undefined4 *)(in_ECX + 0x108) = 0x4f60;
  *(undefined4 *)(in_ECX + 0x10c) = 1;
  *(undefined4 *)(in_ECX + 0x114) = 0;
  *(undefined4 *)(in_ECX + 0x1c80) = 0;
  *(undefined4 *)(in_ECX + 0x1c84) = 0;
  *(undefined4 *)(in_ECX + 0x1c88) = 0;
  *(undefined4 *)(in_ECX + 0x1c8c) = 0;
  *(undefined4 *)(in_ECX + 0x1c90) = 0;
  *(undefined4 *)(in_ECX + 0x1c94) = 1;
  *(undefined4 *)(in_ECX + 0x1cb8) = 0;
  *(undefined4 *)(in_ECX + 0x1cbc) = 0;
  *(undefined4 *)(in_ECX + 0x1cc4) = 0;
  *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
  *(undefined4 *)(in_ECX + 0x3e20) = 0;
  *(undefined4 *)(in_ECX + 0x3e24) = 0;
  *(undefined4 *)(in_ECX + 0x3e28) = 0;
  *(undefined4 *)(in_ECX + 0x3e2c) = 0;
  *(char **)(in_ECX + 0x3e30) = "Please set the range of video";
  *(char **)(in_ECX + 0x3e34) = "The video is being decoding";
  *(undefined4 *)(in_ECX + 0x3e40) = 0;
  *(undefined4 *)(in_ECX + 0x3e38) = 0x42ff0000;
  *(undefined4 *)(in_ECX + 0x3e3c) = 0;
  *(undefined4 *)(in_ECX + 0x3e44) = 0;
  *(undefined4 *)(in_ECX + 0x3e48) = 0;
  *(undefined4 *)(in_ECX + 0x3e4c) = 0;
  *(undefined4 *)(in_ECX + 0x3e50) = 0;
  *(undefined4 *)(in_ECX + 0x3e54) = 0;
  *(undefined4 *)(in_ECX + 0x3e58) = 0;
  *(undefined4 *)(in_ECX + 0x3e5c) = 0;
  *(CDialogEx **)(in_ECX + 0x3e60) = in_ECX + 0x3e40;
  *(CDialogEx **)(in_ECX + 0x3e64) = in_ECX + 0x3e68;
  *(undefined4 *)(in_ECX + 0x3e6c) = 0;
  **(undefined4 **)(in_ECX + 0x3e64) = 0;
  *(undefined4 *)(in_ECX + 0x3e78) = 0;
  *(undefined4 *)(in_ECX + 0x3e70) = 0x42ff0000;
  *(undefined4 *)(in_ECX + 0x3e74) = 0;
  *(undefined4 *)(in_ECX + 0x3e7c) = 0;
  *(undefined4 *)(in_ECX + 16000) = 0;
  *(undefined4 *)(in_ECX + 0x3e84) = 0;
  *(undefined4 *)(in_ECX + 0x3e88) = 0;
  *(undefined4 *)(in_ECX + 0x3e8c) = 0;
  *(undefined4 *)(in_ECX + 0x3e90) = 0;
  *(undefined4 *)(in_ECX + 0x3e94) = 0;
  *(CDialogEx **)(in_ECX + 0x3e98) = in_ECX + 0x3e78;
  *(CDialogEx **)(in_ECX + 0x3e9c) = in_ECX + 0x3ea0;
  *(undefined4 *)(in_ECX + 0x3ea4) = 0;
  **(undefined4 **)(in_ECX + 0x3e9c) = 0;
  *(undefined4 *)(in_ECX + 0x3eb0) = 0;
  *(undefined4 *)(in_ECX + 0x3ea8) = 0x42ff0000;
  *(undefined4 *)(in_ECX + 0x3eac) = 0;
  *(undefined4 *)(in_ECX + 0x3eb4) = 0;
  *(undefined4 *)(in_ECX + 0x3eb8) = 0;
  *(undefined4 *)(in_ECX + 0x3ebc) = 0;
  *(undefined4 *)(in_ECX + 0x3ec0) = 0;
  *(undefined4 *)(in_ECX + 0x3ec4) = 0;
  *(undefined4 *)(in_ECX + 0x3ec8) = 0;
  *(undefined4 *)(in_ECX + 0x3ecc) = 0;
  *(CDialogEx **)(in_ECX + 0x3ed0) = in_ECX + 0x3eb0;
  *(CDialogEx **)(in_ECX + 0x3ed4) = in_ECX + 0x3ed8;
  *(undefined4 *)(in_ECX + 0x3edc) = 0;
  **(undefined4 **)(in_ECX + 0x3ed4) = 0;
  in_ECX[0x3ee1] = (CDialogEx)0x1;
  *(undefined4 *)(in_ECX + 0x44bc) = 0x1471;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)(in_ECX + 0x44c0));
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)(in_ECX + 0x44c4));
  local_8._0_1_ = 5;
  *(undefined4 *)(in_ECX + 0x44d8) = 0;
  *(undefined4 *)(in_ECX + 0x44e4) = 0;
  *(undefined4 *)(in_ECX + 0x44e8) = 0;
  CWnd::CWnd((CWnd *)(in_ECX + 0x44f0));
  *(undefined ***)(in_ECX + 0x44f0) = Lifeihai_CListCtrl::vftable;
  *(undefined ***)(in_ECX + 0x4570) =
       CMap<unsigned_long,unsigned_long&,unsigned_long,unsigned_long&>::vftable;
  *(undefined4 *)(in_ECX + 0x4574) = 0;
  *(undefined4 *)(in_ECX + 0x4578) = 0x11;
  *(undefined4 *)(in_ECX + 0x457c) = 0;
  *(undefined4 *)(in_ECX + 0x4580) = 0;
  *(undefined4 *)(in_ECX + 0x4584) = 0;
  *(undefined4 *)(in_ECX + 0x4588) = 10;
  *(undefined4 *)(in_ECX + 0x458c) = 0x1471;
  *(undefined4 *)(in_ECX + 0x4590) = 0xd3c;
  *(undefined4 *)(in_ECX + 0x4594) = 0x2281;
  *(undefined4 *)(in_ECX + 0x4598) = 0x522;
  *(undefined4 *)(in_ECX + 0x459c) = 9999;
  *(undefined4 *)(in_ECX + 0x45a0) = 0;
  *(undefined4 *)(in_ECX + 0x45a4) = 0;
  *(undefined4 *)(in_ECX + 0x45a8) = 0;
  local_8 = CONCAT31(local_8._1_3_,6);
  AfxGetModuleState();
  lpIconName = (LPCWSTR)0x9c;
  hInstance = AfxFindResourceHandle((char *)0x9c,(char *)0xe);
  pHVar1 = LoadIconW(hInstance,lpIconName);
  *(HICON *)(in_ECX + 0xd0) = pHVar1;
  ExceptionList = local_10;
  return;
}

