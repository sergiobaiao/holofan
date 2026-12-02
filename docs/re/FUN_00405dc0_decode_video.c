
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00405dc0(void)

{
  float fVar1;
  bool bVar2;
  byte bVar3;
  tagOFNA *ptVar4;
  int iVar5;
  CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *pCVar6;
  char *pcVar7;
  uint uVar8;
  char cVar9;
  CWnd CVar10;
  ushort uVar11;
  byte bVar16;
  CWnd *in_ECX;
  int iVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  byte bVar17;
  ushort uVar18;
  int iVar19;
  CWnd *pCVar20;
  uint uVar21;
  char cVar22;
  byte bVar23;
  char cVar25;
  ushort uVar24;
  _IplImage *p_Var26;
  CWnd *this;
  undefined4 *puVar27;
  int iVar28;
  uint *puVar29;
  uint *puVar30;
  byte *pbVar31;
  code *pcVar32;
  float fVar33;
  double dVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  int *piVar37;
  undefined **local_724 [52];
  undefined4 local_654;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_650 [4];
  char local_64c;
  VideoCapture local_644 [20];
  CFile local_630 [20];
  CFile local_61c [20];
  undefined4 local_608;
  Mat *local_604;
  undefined4 local_600;
  undefined4 local_5fc;
  undefined4 local_5f8;
  Mat *local_5f4;
  undefined4 local_5f0;
  undefined4 local_5ec;
  undefined4 local_5e8;
  Mat *local_5e4;
  undefined4 local_5e0;
  undefined4 local_5dc;
  undefined4 local_5d8;
  Mat *local_5d4;
  undefined4 local_5d0;
  undefined4 local_5cc;
  undefined4 local_5c8;
  CWnd *local_5c4;
  undefined4 local_5c0;
  undefined4 local_5bc;
  VideoCapture local_5b8 [20];
  int local_5a4;
  int local_5a0;
  byte *local_59c;
  int local_598;
  float local_594;
  float local_590;
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> local_58c [4];
  int local_588;
  char *local_584;
  int local_580;
  void *local_57c;
  char *local_578;
  CWnd *local_574;
  String local_570 [4];
  uint local_56c;
  byte local_565;
  float local_564;
  byte local_55f;
  byte local_55e;
  byte local_55d;
  undefined4 local_55c [17];
  void *local_518;
  CFileDialog local_4ec [736];
  undefined4 local_20c [28];
  undefined1 local_19c [224];
  _IplImage local_bc [112];
  Mat local_4c [16];
  int local_3c;
  int *local_20;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0040c5a6;
  local_10 = ExceptionList;
  local_14 = DAT_00412014 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_574 = in_ECX;
  FUN_00402b60(local_14);
  CFileDialog::CFileDialog
            (local_4ec,1,(char *)0x0,(char *)0x0,0x1804,"The file to be decoded All Files(*.*)|*.*|"
             ,(CWnd *)0x0,0,1);
  local_8._0_1_ = 0;
  local_8._1_3_ = 0;
  ptVar4 = CFileDialog::GetOFN(local_4ec);
  *(char **)(ptVar4 + 0x30) = "Please select the file to be decoded";
  iVar5 = CFileDialog::DoModal(local_4ec);
  if (iVar5 != 1) {
    *(undefined4 *)(in_ECX + 0x1cc4) = 0;
    CWnd::SetDlgItemTextA(in_ECX,1000,"Decode Video");
    goto LAB_00406276;
  }
  pCVar6 = (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
           CFileDialog::GetFolderPath(local_4ec);
  local_8._0_1_ = 1;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)(in_ECX + 0x44c4),
             pCVar6);
  local_8._0_1_ = 0;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_564);
  piVar37 = &local_588;
  CFileDialog::GetPathName(local_4ec);
  local_8._0_1_ = 2;
  pcVar7 = ATL::CSimpleStringT<char,1>::GetBuffer
                     ((CSimpleStringT<char,1> *)&local_588,*(int *)(local_588 + -0xc));
  local_578 = pcVar7;
  FUN_00409ca0(&DAT_0040e348,piVar37);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_58c);
  local_8._0_1_ = 4;
  CDialogEx::CDialogEx((CDialogEx *)local_724,0x99,(CWnd *)0x0);
  local_724[0] = Input_Decode_File_Name::vftable;
  local_654 = 0;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_650);
  local_64c = -1;
  local_8._0_1_ = 5;
  CDialog::DoModal((CDialog *)local_724);
  if (local_64c != -1) {
    if (local_64c == '\0') {
      iVar5 = 1;
      do {
        in_ECX[iVar5 + 0x1cc7] = SUB41((uint)((iVar5 + -1) * iVar5 * iVar5) >> 0x10,0);
        iVar5 = iVar5 + 1;
      } while (iVar5 < 0x101);
    }
    else {
      iVar5 = 0;
      if (local_64c == '\x01') {
        do {
          iVar28 = iVar5 + 0x1cc8;
          iVar19 = (int)(in_ECX + iVar28 + (-0x1cc7 - (int)in_ECX)) * iVar5;
          iVar5 = iVar5 + 1;
          in_ECX[iVar28] = SUB41((uint)iVar19 >> 8,0);
        } while (iVar5 < 0x100);
      }
      else {
        do {
          if (iVar5 < 0xb5) {
            in_ECX[iVar5 + 0x1cc8] =
                 SUB41((int)(in_ECX + iVar5 + 0x1cc8 + (-0x1cc7 - (int)in_ECX)) * iVar5 >> 7,0);
          }
          else {
            in_ECX[iVar5 + 0x1cc8] = (CWnd)0xff;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 0x100);
      }
    }
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_580,
               (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
               local_650);
    local_8._0_1_ = 6;
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_584,
               (CSimpleStringT<char,1> *)&local_580);
    local_8._0_1_ = 5;
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_580);
    pCVar6 = (CStringT<char,class_StrTraitMFC_DLL<char,class_ATL::ChTraitsCRT<char>_>_> *)
             FUN_00409ca0(&DAT_0040e514);
    local_8._0_1_ = 7;
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator=(local_58c,pCVar6);
    local_8._0_1_ = 5;
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
    ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_564);
    ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
              ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_584,".BIN");
    uVar36 = 1;
    uVar35 = *(undefined4 *)(in_ECX + 0x3e30);
    cvNamedWindow();
    cvDestroyWindow(*(undefined4 *)(in_ECX + 0x3e30),uVar35,uVar36);
    FUN_00401820(pcVar7);
    local_8._0_1_ = 8;
    cv::VideoCapture::VideoCapture(local_5b8,local_570);
    local_8._0_1_ = 0xb;
    cv::String::deallocate(local_570);
    local_8._0_1_ = 10;
    bVar2 = cv::VideoCapture::isOpened(local_5b8);
    if (bVar2) {
      do {
        while( true ) {
          if (*(int *)(in_ECX + 0x1cc4) != 1) {
            cvDestroyAllWindows();
            cv::VideoCapture::release(local_5b8);
            cvNamedWindow();
            CFile::CFile(local_61c);
            local_8._0_1_ = 0xd;
            CFile::Open(local_61c,local_584,0x1002,(CFileException *)0x0);
            FUN_00401820(local_578);
            local_8._0_1_ = 0xe;
            cv::VideoCapture::VideoCapture(local_644,(String *)&local_594);
            local_8._0_1_ = 0x11;
            cv::String::deallocate((String *)&local_594);
            local_8._0_1_ = 0x10;
            *(undefined4 *)(in_ECX + 0x3e1c) = 0;
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
            CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c,
                       "ffmpeg -i \"");
            local_8._0_1_ = 0x12;
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c,
                       (CSimpleStringT<char,1> *)&local_588);
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c,
                       " \" -f mp3 -y -vn  \"");
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c,
                       (CSimpleStringT<char,1> *)local_58c);
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::operator+=
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c,
                       "\"");
            ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::Replace
                      ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c,
                       "\\","/");
            CFile::CFile(local_630);
            local_8._0_1_ = 0x13;
            CFile::Open(local_630,"Creat_Mp3_File.bat",0x1002,(CFileException *)0x0);
            CFile::Write(local_630,local_57c,*(uint *)((int)local_57c + -0xc));
            pcVar32 = Close_exref;
            CFile::Close(local_630);
            system("Creat_Mp3_File.bat");
            this = local_574;
            cv::Mat::zeros(local_19c,*(undefined4 *)(local_574 + 0x3dcc),
                           *(undefined4 *)(local_574 + 0x3dd0),0x10);
            local_8._0_1_ = 0x14;
            FUN_004018b0(local_4c);
            local_8._0_1_ = 0x16;
            FUN_00401460();
            FUN_00401460();
            FUN_00401460();
            fVar1 = DAT_0071264c;
            *(int *)(this + 0x44cc) = (int)((float)(DAT_0071265c - _DAT_00712654) * DAT_0071264c);
            fVar33 = (float)DAT_00712664;
            *(int *)(this + 0x44d0) = (int)((float)(DAT_00712658 - _DAT_00712650) * fVar1);
            *(int *)(this + 0x44d4) = (int)(fVar33 * fVar1);
            iVar5 = *(int *)(this + 0x1cc4);
            if (iVar5 != 2) goto LAB_0040881b;
            pCVar20 = this + 0x3e70;
            goto LAB_004064d3;
          }
          local_5c0 = 0;
          local_5bc = 0;
          local_5c8 = 0x2010000;
          local_8._0_1_ = 0xc;
          local_5c4 = in_ECX + 0x3e70;
          bVar2 = cv::VideoCapture::read(local_5b8,(_OutputArray *)&local_5c8);
          local_8._0_1_ = 10;
          if (!bVar2) break;
          dVar34 = cv::VideoCapture::get(local_5b8,5);
          local_564 = (float)dVar34;
          *(float *)(in_ECX + 0x3e14) = local_564;
          *(float *)(in_ECX + 0x3e18) =
               (local_564 - *(float *)(in_ECX + 0x3e10)) / *(float *)(in_ECX + 0x3e10);
          FUN_00402420();
        }
        cv::VideoCapture::release(local_5b8);
        local_8._0_1_ = 5;
        cv::VideoCapture::~VideoCapture(local_5b8);
        FUN_00401820(pcVar7);
        local_8._0_1_ = 8;
        cv::VideoCapture::VideoCapture(local_5b8,local_570);
        local_8._0_1_ = 0xb;
        cv::String::deallocate(local_570);
        local_8._0_1_ = 10;
        bVar2 = cv::VideoCapture::isOpened(local_5b8);
      } while (bVar2);
    }
    cv::VideoCapture::release(local_5b8);
    *(undefined4 *)(in_ECX + 0x1cc4) = 0;
    AfxMessageBox("Failed to open the video!",0,0);
    goto LAB_00406225;
  }
  *(undefined4 *)(in_ECX + 0x1cc4) = 0;
  CWnd::SetDlgItemTextA(in_ECX,1000,"Decode Video");
  AfxMessageBox("Cancle decoding!",0,0);
  goto LAB_00406231;
LAB_004064d3:
  do {
    local_5d0 = 0;
    local_5cc = 0;
    local_5d8 = 0x2010000;
    local_8._0_1_ = 0x17;
    local_5d4 = (Mat *)pCVar20;
    bVar2 = cv::VideoCapture::read(local_644,(_OutputArray *)&local_5d8);
    local_8._0_1_ = 0x16;
    if (!bVar2) {
      CFile::Close(local_61c);
      FUN_004014b0();
      cv::VideoCapture::release(local_644);
      cvDestroyWindow(*(undefined4 *)(this + 0x3e34));
      *(undefined4 *)(this + 0x1cc4) = 0;
      CWnd::SetDlgItemTextA(this,1000,"Decode Video");
      AfxMessageBox("Finished.",0,0);
      goto LAB_004088d9;
    }
    if (*(float *)(this + 0x3e1c) <= 1.0) {
      local_5e0 = 0;
      local_5dc = 0;
      local_5e8 = 0x1010000;
      local_8._0_1_ = 0x18;
      local_5e4 = (Mat *)pCVar20;
      FUN_00401820(*(undefined4 *)(this + 0x3e34));
      local_8._0_1_ = 0x19;
      cv::imshow((String *)&local_5c0,(_InputArray *)&local_5e8);
      local_8._0_1_ = 0x1a;
      cv::String::deallocate((String *)&local_5c0);
      local_8 = CONCAT31(local_8._1_3_,0x16);
      cv::waitKey(1);
      *(float *)(this + 0x3e1c) = *(float *)(this + 0x3e18) + *(float *)(this + 0x3e1c);
      _IplImage::_IplImage(local_bc,(Mat *)pCVar20);
      p_Var26 = local_bc;
      puVar27 = local_20c;
      for (iVar5 = 0x1c; iVar5 != 0; iVar5 = iVar5 + -1) {
        *puVar27 = *(undefined4 *)p_Var26;
        p_Var26 = p_Var26 + 4;
        puVar27 = puVar27 + 1;
      }
      _IplImage::_IplImage(local_bc,local_4c);
      this = local_574;
      p_Var26 = local_bc;
      puVar27 = local_55c;
      for (iVar5 = 0x1c; iVar5 != 0; iVar5 = iVar5 + -1) {
        *puVar27 = *(undefined4 *)p_Var26;
        p_Var26 = p_Var26 + 4;
        puVar27 = puVar27 + 1;
      }
      local_594 = (float)*(int *)(local_574 + 0x44cc);
      local_590 = (float)*(int *)(local_574 + 0x44d0);
      cvLinearPolar(local_20c,local_55c,local_594,local_590,(double)*(int *)(local_574 + 0x44d4),2);
      local_604 = local_4c;
      local_5f0 = 0;
      local_5ec = 0;
      local_5f8 = 0x2010000;
      local_600 = 0;
      local_5fc = 0;
      local_608 = 0x1010000;
      local_8._0_1_ = 0x1c;
      local_5f4 = local_604;
      cv::cvtColor((_InputArray *)&local_608,(_OutputArray *)&local_5f8,4,0);
      local_8._0_1_ = 0x16;
      iVar5 = *(int *)(this + 0x3dd0);
      iVar28 = 0;
      if (0 < iVar5) {
        do {
          iVar5 = 0;
          if (0 < *(int *)(this + 0x3dcc)) {
            iVar19 = 0;
            do {
              iVar19 = iVar19 + 3;
              iVar5 = iVar5 + 1;
              iVar12 = *local_20 * iVar28 + local_3c;
              *(CWnd *)(iVar12 + -3 + iVar19) = this[*(byte *)(iVar12 + -3 + iVar19) + 0x1cc8];
              iVar12 = *local_20 * iVar28 + local_3c;
              *(CWnd *)(iVar12 + -2 + iVar19) = this[*(byte *)(iVar12 + -2 + iVar19) + 0x1cc8];
              iVar12 = *local_20 * iVar28 + local_3c;
              *(CWnd *)(iVar12 + -1 + iVar19) = this[*(byte *)(iVar12 + -1 + iVar19) + 0x1cc8];
            } while (iVar5 < *(int *)(this + 0x3dcc));
          }
          iVar5 = *(int *)(this + 0x3dd0);
          iVar28 = iVar28 + 1;
        } while (iVar28 < iVar5);
      }
      CVar10 = this[0x3dc8];
      if ((CVar10 == (CWnd)0xe) || (CVar10 == (CWnd)0x3)) {
LAB_00406936:
        if ((CVar10 == (CWnd)0x4) || (CVar10 == (CWnd)0x9)) {
LAB_00406e5f:
          uVar8 = 0;
          if (0 < iVar5) {
            uVar21 = 0;
            do {
              uVar8 = uVar8 + 3;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8)) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 1) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 2) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dcc)) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 1 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 2 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 3) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 4) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 5) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 3 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 4 + (int)local_518) = 0;
              iVar5 = uVar21 * 4;
              uVar21 = uVar8 & 0xffff;
              *(undefined1 *)(*(int *)(this + iVar5 + 0x1dcc) + 5 + (int)local_518) = 0;
              iVar5 = *(int *)(this + 0x3dd0);
            } while ((int)uVar21 < iVar5);
          }
          uVar8 = 0;
          if (0 < iVar5) {
            uVar21 = 0;
            do {
              uVar8 = uVar8 + 4;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 6 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 7 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 8 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 6 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 7 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 8 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0) + 6) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0) + 7) = 0;
              iVar5 = uVar21 * 4;
              uVar21 = uVar8 & 0xffff;
              *(undefined1 *)((int)local_518 + *(int *)(this + iVar5 + 0x1dd0) + 8) = 0;
              iVar5 = *(int *)(this + 0x3dd0);
            } while ((int)uVar21 < iVar5);
          }
          uVar8 = 0;
          if (0 < iVar5) {
            uVar21 = 0;
            do {
              uVar8 = uVar8 + 0xc;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 0xb + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 0xb + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 10) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 0xb) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1de0) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1de0) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1de0) + 0xb + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1de4) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1de4) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1de4) + 0xb + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dec) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dec) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dec) + 0xb + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 10) = 0;
              iVar5 = uVar21 * 4;
              uVar21 = uVar8 & 0xffff;
              *(undefined1 *)((int)local_518 + *(int *)(this + iVar5 + 0x1df4) + 0xb) = 0;
              iVar5 = *(int *)(this + 0x3dd0);
            } while ((int)uVar21 < iVar5);
          }
        }
        else {
          uVar8 = 0;
          if (0 < iVar5) {
            uVar21 = 0;
            do {
              uVar8 = uVar8 + 6;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8)) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 1 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 2 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dcc)) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 1 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 2 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0)) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0) + 1) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0) + 2) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd4)) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd4) + 1 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd4) + 2 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8)) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd8) + 1 + (int)local_518) = 0;
              iVar5 = uVar21 * 4;
              uVar21 = uVar8 & 0xffff;
              *(undefined1 *)(*(int *)(this + iVar5 + 0x1dd8) + 2 + (int)local_518) = 0;
              iVar5 = *(int *)(this + 0x3dd0);
            } while ((int)uVar21 < iVar5);
          }
          uVar8 = 0;
          if (0 < iVar5) {
            uVar21 = 0;
            do {
              uVar8 = uVar8 + 4;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 3 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 4 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 5 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 3 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 4 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dcc) + 5 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0) + 3) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd0) + 4) = 0;
              iVar5 = uVar21 * 4;
              uVar21 = uVar8 & 0xffff;
              *(undefined1 *)((int)local_518 + *(int *)(this + iVar5 + 0x1dd0) + 5) = 0;
              iVar5 = *(int *)(this + 0x3dd0);
            } while ((int)uVar21 < iVar5);
          }
          uVar8 = 0;
          if (0 < iVar5) {
            uVar21 = 0;
            do {
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 6 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 7 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 8 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 6 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 7 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 8 + (int)local_518) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 6) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 7) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 8) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de0) + 6) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de0) + 7) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de0) + 8) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de4) + 6) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de4) + 7) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de4) + 8) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dec) + 6) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dec) + 7) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dec) + 8) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 6) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 7) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 8) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 0xb + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dd0) + 0xb + (int)local_518) = 0;
              uVar8 = uVar8 + 0xc;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 10) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dd8) + 0xb) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de0) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de0) + 10) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de0) + 0xb) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de4) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de4) + 10) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1de4) + 0xb) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dec) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dec) + 10) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dec) + 0xb) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 9) = 0;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1df4) + 10) = 0;
              iVar5 = uVar21 * 4;
              uVar21 = uVar8 & 0xffff;
              *(undefined1 *)((int)local_518 + *(int *)(this + iVar5 + 0x1df4) + 0xb) = 0;
              iVar5 = *(int *)(this + 0x3dd0);
            } while ((int)uVar21 < iVar5);
          }
        }
        uVar8 = 0;
        if (0 < iVar5) {
          uVar21 = 0;
          do {
            uVar8 = uVar8 + 2;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0xc) = 0;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0xd) = 0;
            iVar5 = uVar21 * 4;
            uVar21 = uVar8 & 0xffff;
            *(undefined1 *)((int)local_518 + *(int *)(this + iVar5 + 0x1dc8) + 0xe) = 0;
            iVar5 = *(int *)(this + 0x3dd0);
          } while ((int)uVar21 < iVar5);
        }
        uVar8 = 0;
        if (0 < iVar5) {
          uVar21 = 0;
          do {
            uVar8 = uVar8 + 3;
            *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 0xf + (int)local_518) = 0;
            *(undefined1 *)(*(int *)(this + uVar21 * 4 + 0x1dc8) + 0x10 + (int)local_518) = 0;
            iVar5 = uVar21 * 4;
            uVar21 = uVar8 & 0xffff;
            *(undefined1 *)(*(int *)(this + iVar5 + 0x1dc8) + 0x11 + (int)local_518) = 0;
            iVar5 = *(int *)(this + 0x3dd0);
          } while ((int)uVar21 < iVar5);
        }
        uVar8 = 0;
        if (0 < iVar5) {
          uVar21 = 0;
          do {
            uVar8 = uVar8 + 4;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0x12) = 0;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0x13) = 0;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0x14) = 0;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0x15) = 0;
            *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + 0x16) = 0;
            iVar5 = uVar21 * 4;
            uVar21 = uVar8 & 0xffff;
            *(undefined1 *)((int)local_518 + *(int *)(this + iVar5 + 0x1dc8) + 0x17) = 0;
            iVar5 = *(int *)(this + 0x3dd0);
          } while ((int)uVar21 < iVar5);
        }
        uVar8 = 0;
        if (0 < iVar5) {
          uVar21 = 0;
          do {
            iVar5 = 0;
            do {
              iVar28 = iVar5 + 1;
              *(undefined1 *)((int)local_518 + *(int *)(this + uVar21 * 4 + 0x1dc8) + iVar5 + 0x18)
                   = 0;
              iVar5 = iVar28;
            } while (iVar28 < 0x12);
            uVar8 = uVar8 + 8;
            uVar21 = uVar8 & 0xffff;
          } while ((int)uVar21 < *(int *)(this + 0x3dd0));
        }
      }
      else {
        if (CVar10 == (CWnd)0x4) goto LAB_00406e5f;
        if ((CVar10 == (CWnd)0x9) || (CVar10 == (CWnd)0x14)) goto LAB_00406936;
        uVar8 = 0;
        local_55d = 0;
        iVar28 = 0;
        local_55f = 0;
        local_55e = 0;
        if (0 < iVar5) {
          pCVar20 = this + 0x1dc8;
          do {
            cVar25 = (char)(uVar8 >> 8);
            if (cVar25 != '\0') {
              *(undefined1 *)((int)local_518 + *(int *)pCVar20) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 1 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 2 + (int)local_518) = 0;
            }
            if (local_55d != 0) {
              *(undefined1 *)(*(int *)pCVar20 + 3 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 4 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 5 + (int)local_518) = 0;
            }
            if (local_55f != 0) {
              *(undefined1 *)(*(int *)pCVar20 + 6 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 7 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 8 + (int)local_518) = 0;
            }
            cVar22 = (char)uVar8;
            if (cVar22 == '\0') {
              *(undefined1 *)(*(int *)pCVar20 + 9 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 10 + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 0xb + (int)local_518) = 0;
            }
            if (local_55e == 0) {
              *(undefined1 *)(*(int *)pCVar20 + 0xc + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 0xd + (int)local_518) = 0;
              *(undefined1 *)(*(int *)pCVar20 + 0xe + (int)local_518) = 0;
            }
            bVar3 = local_55e + 1;
            iVar28 = iVar28 + 1;
            pCVar20 = pCVar20 + 4;
            bVar2 = local_55e != 0xb;
            local_55e = 0;
            if (bVar2) {
              local_55e = bVar3;
            }
            cVar9 = '\0';
            if (cVar25 != '\x17') {
              cVar9 = cVar25 + '\x01';
            }
            bVar3 = local_55d + 1;
            bVar2 = local_55d != 5;
            local_55d = 0;
            if (bVar2) {
              local_55d = bVar3;
            }
            bVar3 = local_55f + 1;
            bVar2 = local_55f != 2;
            local_55f = 0;
            if (bVar2) {
              local_55f = bVar3;
            }
            uVar8 = (uint)CONCAT11(cVar9,-(cVar22 != '\x01') & cVar22 + 1U);
          } while (iVar28 < *(int *)(this + 0x3dd0));
        }
      }
      memcpy(&DAT_00512648,local_518,*(size_t *)(this + 0x3e00));
      iVar5 = 0;
      local_5a4 = 0;
      local_564 = 0.0;
      if (*(int *)(this + 0x3dd0) < 1) {
        iVar28 = *(int *)(this + 0x3e08);
      }
      else {
        do {
          iVar28 = *(int *)(this + 0x3e08);
          if (iVar28 == 0) {
            iVar28 = *(int *)(this + 0x3e04);
          }
          iVar28 = iVar28 - *(int *)(this + 0x3dd4);
          *(int *)(this + 0x3e08) = iVar28;
          local_5a0 = 0;
          local_578 = (char *)0x0;
          if (0 < *(int *)(this + 0x3dd8)) {
            do {
              local_59c = &DAT_00512648 + iVar5;
              local_56c = *(int *)(this + 0x3e08) - local_5a0;
              local_598 = 0;
              do {
                local_580 = (local_56c - local_598) + *(int *)(this + 0x3ddc);
                if (this[0x3dc9] == (CWnd)0x0) {
                  local_55d = local_59c[7];
                }
                else {
                  local_55d = local_59c[7];
                  uVar8 = CONCAT11(local_59c[2],local_59c[5]) & 0xffffff02;
                  uVar11 = CONCAT11(local_59c[4],
                                    ((local_55d * '\x02' | local_59c[6] & 1) * '\x02' |
                                    local_59c[5] & 1) * '\x02' | local_59c[4] & 1) & 0x2ff;
                  uVar18 = CONCAT11(local_59c[3],local_59c[6]) & 0x202;
                  uVar24 = (ushort)uVar8 & 0x2ff;
                  *(byte *)((int)&DAT_00612648 + local_580 + *(int *)(this + 0x3dfc)) =
                       ((((char)uVar11 * '\x02' | local_59c[3] & 1) * '\x02' |
                        (byte)(uVar8 >> 8) & 1) * '\x02' | local_59c[1] & 1) * '\x02' |
                       *local_59c & 1;
                  uVar8 = CONCAT11((char)(uVar11 >> 8),local_55d) & 0xfffffffe;
                  *(byte *)((int)&DAT_00612648 + local_580 + *(int *)(local_574 + 0x3df8)) =
                       ((((((char)uVar8 * '\x02' | (byte)uVar18) * '\x02' | (byte)uVar24) * '\x02' |
                         (byte)(uVar8 >> 8)) * '\x02' | (byte)(uVar18 >> 8)) * '\x02' |
                       (byte)(uVar24 >> 8)) * '\x02' | *local_59c >> 1 & 1 | local_59c[1] & 2;
                  this = local_574;
                }
                local_55e = local_59c[6];
                local_565 = local_59c[5];
                bVar3 = local_59c[4];
                bVar16 = local_59c[3];
                uVar8 = CONCAT11(local_59c[1],bVar3) & 0xffffff04;
                uVar13 = CONCAT11(local_59c[2],local_565) & 0xffffff04;
                bVar23 = *local_59c >> 1;
                local_55f = (byte)(uVar8 >> 8);
                uVar21 = CONCAT31((int3)(uVar8 >> 8),bVar16) & 0xffffff04;
                uVar14 = CONCAT31((int3)(uVar13 >> 8),(char)(uVar21 >> 8)) & 0xffffff04;
                uVar15 = CONCAT31((int3)(uVar14 >> 8),local_55f) & 0xffffff08;
                *(byte *)((int)&DAT_00612648 + *(int *)(this + 0x3df4) + local_580) =
                     (((((local_55d & 0xfc) * '\x02' | local_55e & 4) * '\x02' | (byte)uVar13) *
                       '\x02' | (byte)uVar8) * '\x02' | (byte)uVar21) * '\x02' |
                     (byte)((byte)uVar14 | bVar23 & 2) >> 1 | (byte)(uVar14 >> 8) & 4;
                uVar8 = CONCAT11(bVar16,local_55d) & 0xfffffff8;
                bVar16 = (byte)(uVar15 >> 8);
                *(byte *)((int)&DAT_00612648 + *(int *)(this + 0x3df0) + local_580) =
                     ((((char)uVar8 * '\x02' | local_55e & 8) * '\x02' | local_565 & 8) * '\x02' |
                     bVar3 & 8) * '\x02' |
                     (byte)((byte)((byte)uVar15 | bVar23 & 4) >> 1 | bVar16 & 8) >> 1 |
                     (byte)(uVar8 >> 8) & 8;
                uVar13 = CONCAT31((int3)(uVar8 >> 8),local_55f) & 0xffffff10;
                uVar8 = CONCAT31((int3)(uVar15 >> 8),local_55d) & 0xfffffff0;
                uVar21 = CONCAT31((int3)(uVar8 >> 8),local_55d) & 0xffffffe0;
                *(byte *)((int)&DAT_00612648 + *(int *)(this + 0x3dec) + local_580) =
                     (byte)((byte)((byte)((byte)uVar13 | bVar23 & 8) >> 1 | bVar16 & 0x10) >> 1 |
                           (byte)(uVar13 >> 8) & 0x10) >> 1 |
                     (((char)uVar8 * '\x02' | local_55e & 0x10) * '\x02' | local_565 & 0x10) *
                     '\x02' | bVar3 & 0x10;
                uVar13 = CONCAT31((int3)(uVar13 >> 8),local_55f) & 0xffffff20;
                bVar17 = (byte)(uVar13 >> 8);
                uVar8 = CONCAT31((int3)(uVar21 >> 8),local_55f) & 0xffffff40;
                *(byte *)((int)&DAT_00612648 + *(int *)(this + 0x3de8) + local_580) =
                     (byte)((byte)((byte)((byte)((byte)uVar13 | bVar23 & 0x10) >> 1 |
                                         (byte)(uVar21 >> 8) & 0x20) >> 1 | bVar17 & 0x20) >> 1 |
                           bVar3 & 0x20) >> 1 | ((char)uVar21 * '\x02' | local_55e & 0x20) * '\x02'
                     | local_565 & 0x20;
                bVar16 = (byte)(uVar8 >> 8);
                uVar11 = CONCAT11(bVar16,(byte)((byte)((byte)((byte)((byte)((byte)uVar8 |
                                                                           bVar23 & 0x20) >> 1 |
                                                                    bVar16 & 0x40) >> 1 |
                                                             bVar17 & 0x40) >> 1 | bVar3 & 0x40) >>
                                                1 | local_565 & 0x40) >> 1 |
                                         (local_55d & 0xc0) * '\x02') & 0x9fff;
                uVar18 = CONCAT11(bVar3,bVar23) & 0x87ff;
                uVar21 = (CONCAT11(bVar17,local_565) & 0x8fff) & 0xffffff83;
                *(byte *)((int)&DAT_00612648 + *(int *)(this + 0x3de4) + local_580) =
                     (byte)uVar11 | local_55e & 0x40;
                uVar8 = CONCAT11((char)(uVar11 >> 8),local_55e) & 0xffffff81;
                local_59c = local_59c + 8;
                *(byte *)((int)&DAT_00612648 + local_580) =
                     (byte)((byte)((byte)((byte)((byte)((byte)(local_55f & 0xbf | (byte)uVar18) >> 1
                                                       | (byte)(uVar8 >> 8)) >> 1 |
                                                (byte)(uVar21 >> 8)) >> 1 | (byte)(uVar18 >> 8)) >>
                                   1 | (byte)uVar21) >> 1 | (byte)uVar8) >> 1 | local_55d & 0x80;
                local_598 = local_598 + 1;
              } while (local_598 < 3);
              local_578 = local_578 + 1;
              iVar5 = local_5a4 + 0x18;
              local_5a0 = local_5a0 + 3;
              local_5a4 = iVar5;
            } while ((int)local_578 < *(int *)(this + 0x3dd8));
            iVar28 = *(int *)(this + 0x3e08);
          }
          local_564 = (float)((int)local_564 + 1);
        } while ((int)local_564 < *(int *)(this + 0x3dd0));
      }
      iVar28 = iVar28 - *(int *)(this + 0x3e0c);
      *(int *)(this + 0x3e08) = iVar28;
      if (iVar28 < 0) {
        do {
          iVar28 = iVar28 + *(int *)(this + 0x3e04);
        } while (iVar28 < 0);
        *(int *)(this + 0x3e08) = iVar28;
      }
      CVar10 = this[0x3dc8];
      if (CVar10 == (CWnd)0x6) {
        puVar29 = (uint *)((int)&DAT_00612648 + 2);
        local_564 = (float)(*(int *)(this + 0x3dd0) << 3);
        if (local_564 != 0.0) {
          do {
            iVar5 = 7;
            do {
              puVar30 = puVar29;
              uVar8 = *puVar30;
              local_56c = uVar8 >> 0x18;
              local_578 = (char *)(uVar8 >> 8);
              bVar17 = (byte)(uVar8 >> 0x10);
              bVar3 = (byte)uVar8;
              *(byte *)puVar30 =
                   (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 | bVar3 & 0x40)
                   >> 1 | bVar3 & 0x80;
              bVar16 = (byte)(uVar8 >> 0x18);
              *(byte *)((int)puVar30 + 1) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                    bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
              bVar3 = (byte)(uVar8 >> 8);
              *(byte *)((int)puVar30 + 2) =
                   (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar3 & 0x40 | bVar16 & 0x81)
                   >> 1 | bVar3 & 0x80;
              *(byte *)((int)puVar30 + 3) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                    bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' |
                   *(byte *)((int)puVar30 + 3) & 1;
              iVar5 = iVar5 + -1;
              puVar29 = puVar30 + 1;
            } while (iVar5 != 0);
            puVar29 = (uint *)((int)puVar30 + 6);
            local_564 = (float)((int)local_564 + -1);
          } while (local_564 != 0.0);
          CVar10 = local_574[0x3dc8];
          local_564 = 0.0;
          this = local_574;
          goto LAB_00407915;
        }
LAB_0040791f:
        if (CVar10 == (CWnd)0x11) goto LAB_00407928;
      }
      else {
LAB_00407915:
        if ((CVar10 != (CWnd)0xa) && (CVar10 != (CWnd)0xe)) goto LAB_0040791f;
LAB_00407928:
        uVar8 = *(int *)(this + 0x3dd0) * 0x90;
        local_56c = uVar8;
        if (uVar8 != 0) {
          pbVar31 = (byte *)((int)&DAT_00612648 + 2);
          do {
            uVar21 = *(uint *)(pbVar31 + -2);
            local_56c = uVar21 >> 0x18;
            local_564 = (float)(uVar21 >> 8);
            bVar17 = (byte)(uVar21 >> 0x10);
            bVar3 = (byte)uVar21;
            pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1
                                        | bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                                bVar3 & 0x40) >> 1 | bVar3 & 0x80;
            bVar16 = (byte)(uVar21 >> 0x18);
            pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4
                           | bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
            bVar3 = (byte)(uVar21 >> 8);
            *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                     bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar3 & 0x40 |
                             bVar16 & 0x81) >> 1 | bVar3 & 0x80;
            pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4
                          | bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
            uVar8 = uVar8 - 1;
            pbVar31 = pbVar31 + 4;
          } while (uVar8 != 0);
          CVar10 = local_574[0x3dc8];
          this = local_574;
        }
      }
      if (CVar10 == (CWnd)0xc) {
        puVar29 = (uint *)((int)&DAT_00612648 + 2);
        local_564 = (float)(*(int *)(this + 0x3dd0) * 6);
        if (local_564 != 0.0) {
          do {
            iVar5 = 10;
            do {
              puVar30 = puVar29;
              uVar8 = *puVar30;
              local_56c = uVar8 >> 0x18;
              local_578 = (char *)(uVar8 >> 8);
              bVar17 = (byte)(uVar8 >> 0x10);
              bVar3 = (byte)uVar8;
              *(byte *)puVar30 =
                   (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 | bVar3 & 0x40)
                   >> 1 | bVar3 & 0x80;
              bVar16 = (byte)(uVar8 >> 0x18);
              *(byte *)((int)puVar30 + 1) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                    bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
              bVar3 = (byte)(uVar8 >> 8);
              *(byte *)((int)puVar30 + 2) =
                   (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar3 & 0x20 | bVar16 & 0x40) >> 1 | bVar3 & 0x40 | bVar16 & 0x81)
                   >> 1 | bVar3 & 0x80;
              *(byte *)((int)puVar30 + 3) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                    bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' |
                   *(byte *)((int)puVar30 + 3) & 1;
              iVar5 = iVar5 + -1;
              puVar29 = puVar30 + 1;
            } while (iVar5 != 0);
            puVar29 = (uint *)((int)puVar30 + 6);
            local_564 = (float)((int)local_564 + -1);
          } while (local_564 != 0.0);
          CVar10 = local_574[0x3dc8];
          local_564 = 0.0;
          this = local_574;
        }
      }
      if (CVar10 == (CWnd)0xd) {
        puVar29 = (uint *)((int)&DAT_00612648 + 2);
        local_564 = (float)(*(int *)(this + 0x3dd0) << 3);
        if (local_564 != 0.0) {
          do {
            iVar5 = 10;
            do {
              puVar30 = puVar29;
              uVar8 = *puVar30;
              local_56c = uVar8 >> 0x18;
              local_578 = (char *)(uVar8 >> 8);
              bVar16 = (byte)(uVar8 >> 0x10);
              bVar3 = (byte)uVar8;
              *(byte *)puVar30 =
                   (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar16 & 0x81 | bVar3 & 0x40)
                   >> 1 | bVar3 & 0x80;
              *(byte *)((int)puVar30 + 1) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                    bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | bVar16 & 1;
              bVar3 = (byte)(uVar8 >> 8);
              bVar16 = (byte)(uVar8 >> 0x18);
              *(byte *)((int)puVar30 + 2) =
                   (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar3 & 0x10 | bVar16 & 0x20) >> 1 |
                                 bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar3 & 0x40 | bVar16 & 0x81)
                   >> 1 | bVar3 & 0x80;
              *(byte *)((int)puVar30 + 3) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar3 & 4 | bVar16 & 8) * '\x02' | bVar3 & 2 |
                    bVar16 & 4) * '\x02' | bVar3 & 1 | bVar16 & 2) * '\x02' |
                   *(byte *)((int)puVar30 + 3) & 1;
              iVar5 = iVar5 + -1;
              puVar29 = puVar30 + 1;
            } while (iVar5 != 0);
            puVar29 = (uint *)((int)puVar30 + 6);
            local_564 = (float)((int)local_564 + -1);
          } while (local_564 != 0.0);
          CVar10 = local_574[0x3dc8];
          local_564 = 0.0;
          this = local_574;
        }
      }
      if ((CVar10 == (CWnd)0xf) &&
         (uVar8 = *(int *)(this + 0x3dd0) * 0x48, local_56c = uVar8, uVar8 != 0)) {
        pbVar31 = (byte *)((int)&DAT_00612648 + 2);
        do {
          uVar21 = *(uint *)(pbVar31 + -2);
          local_56c = uVar21 >> 0x18;
          local_564 = (float)(uVar21 >> 8);
          bVar17 = (byte)(uVar21 >> 0x10);
          bVar3 = (byte)uVar21;
          pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                      bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                              bVar3 & 0x40) >> 1 | bVar3 & 0x80;
          bVar16 = (byte)(uVar21 >> 0x18);
          pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                         bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
          bVar3 = (byte)(uVar21 >> 8);
          *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                   bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar3 & 0x40 | bVar16 & 0x81
                           ) >> 1 | bVar3 & 0x80;
          pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                        bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
          uVar8 = uVar8 - 1;
          pbVar31 = pbVar31 + 4;
        } while (uVar8 != 0);
        CVar10 = local_574[0x3dc8];
        this = local_574;
      }
      if ((CVar10 == (CWnd)0x10) &&
         (uVar8 = *(int *)(this + 0x3dd0) * 0x30, local_56c = uVar8, uVar8 != 0)) {
        pbVar31 = (byte *)((int)&DAT_00612648 + 2);
        do {
          uVar21 = *(uint *)(pbVar31 + -2);
          local_56c = uVar21 >> 0x18;
          local_564 = (float)(uVar21 >> 8);
          bVar17 = (byte)(uVar21 >> 0x10);
          bVar3 = (byte)uVar21;
          pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                      bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                              bVar3 & 0x40) >> 1 | bVar3 & 0x80;
          bVar16 = (byte)(uVar21 >> 0x18);
          pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                         bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
          bVar3 = (byte)(uVar21 >> 8);
          *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                   bVar3 & 0x20 | bVar16 & 0x40) >> 1 | bVar3 & 0x40 | bVar16 & 0x81
                           ) >> 1 | bVar3 & 0x80;
          pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                        bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
          uVar8 = uVar8 - 1;
          pbVar31 = pbVar31 + 4;
        } while (uVar8 != 0);
        CVar10 = local_574[0x3dc8];
        this = local_574;
      }
      if ((CVar10 == (CWnd)0xb) &&
         (uVar8 = *(int *)(this + 0x3dd0) * 0x24, local_56c = uVar8, uVar8 != 0)) {
        pbVar31 = (byte *)((int)&DAT_00612648 + 2);
        do {
          uVar21 = *(uint *)(pbVar31 + -2);
          local_56c = uVar21 >> 0x18;
          local_564 = (float)(uVar21 >> 8);
          bVar17 = (byte)(uVar21 >> 0x10);
          bVar3 = (byte)uVar21;
          pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                      bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                              bVar3 & 0x40) >> 1 | bVar3 & 0x80;
          bVar16 = (byte)(uVar21 >> 0x18);
          pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                         bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
          bVar3 = (byte)(uVar21 >> 8);
          *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                   bVar3 & 0x20 | bVar16 & 0x40) >> 1 | bVar3 & 0x40 | bVar16 & 0x81
                           ) >> 1 | bVar3 & 0x80;
          pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                        bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
          uVar8 = uVar8 - 1;
          pbVar31 = pbVar31 + 4;
        } while (uVar8 != 0);
        CVar10 = local_574[0x3dc8];
        this = local_574;
      }
      if (CVar10 == (CWnd)0x3) {
        uVar8 = *(int *)(this + 0x3dd0) * 0xa8;
        local_56c = uVar8;
        if (uVar8 != 0) {
          pbVar31 = (byte *)((int)&DAT_00612648 + 2);
          do {
            uVar21 = *(uint *)(pbVar31 + -2);
            local_56c = uVar21 >> 0x18;
            local_564 = (float)(uVar21 >> 8);
            bVar17 = (byte)(uVar21 >> 0x10);
            bVar3 = (byte)uVar21;
            pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1
                                        | bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                                bVar3 & 0x40) >> 1 | bVar3 & 0x80;
            bVar16 = (byte)(uVar21 >> 0x18);
            pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4
                           | bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
            bVar3 = (byte)(uVar21 >> 8);
            *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                     bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar3 & 0x40 |
                             bVar16 & 0x81) >> 1 | bVar3 & 0x80;
            pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4
                          | bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
            uVar8 = uVar8 - 1;
            pbVar31 = pbVar31 + 4;
          } while (uVar8 != 0);
          CVar10 = local_574[0x3dc8];
          this = local_574;
          goto LAB_0040827c;
        }
LAB_00408281:
        if (CVar10 == (CWnd)0x9) goto LAB_0040828a;
      }
      else {
LAB_0040827c:
        if (CVar10 != (CWnd)0x4) goto LAB_00408281;
LAB_0040828a:
        uVar8 = *(int *)(this + 0x3dd0) * 0xc0;
        local_56c = uVar8;
        if (uVar8 != 0) {
          pbVar31 = (byte *)((int)&DAT_00612648 + 2);
          do {
            uVar21 = *(uint *)(pbVar31 + -2);
            local_56c = uVar21 >> 0x18;
            local_564 = (float)(uVar21 >> 8);
            bVar17 = (byte)(uVar21 >> 0x10);
            bVar3 = (byte)uVar21;
            pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1
                                        | bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                                bVar3 & 0x40) >> 1 | bVar3 & 0x80;
            bVar16 = (byte)(uVar21 >> 0x18);
            pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4
                           | bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
            bVar3 = (byte)(uVar21 >> 8);
            *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                     bVar3 & 0x20 | bVar16 & 0x40) >> 1 | bVar3 & 0x40 |
                             bVar16 & 0x81) >> 1 | bVar3 & 0x80;
            pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4
                          | bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
            uVar8 = uVar8 - 1;
            pbVar31 = pbVar31 + 4;
          } while (uVar8 != 0);
          CVar10 = local_574[0x3dc8];
          this = local_574;
        }
      }
      if (CVar10 == (CWnd)0x12) {
        puVar29 = (uint *)((int)&DAT_00612648 + 2);
        local_564 = (float)(*(int *)(this + 0x3dd0) << 3);
        if (local_564 != 0.0) {
          do {
            iVar5 = 4;
            do {
              puVar30 = puVar29;
              uVar8 = *puVar30;
              local_56c = uVar8 >> 0x18;
              local_578 = (char *)(uVar8 >> 8);
              bVar17 = (byte)(uVar8 >> 0x10);
              bVar3 = (byte)uVar8;
              *(byte *)puVar30 =
                   (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 | bVar3 & 0x40)
                   >> 1 | bVar3 & 0x80;
              bVar16 = (byte)(uVar8 >> 0x18);
              *(byte *)((int)puVar30 + 1) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                    bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
              bVar3 = (byte)(uVar8 >> 8);
              *(byte *)((int)puVar30 + 2) =
                   (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar3 & 0x20 | bVar16 & 0x40) >> 1 | bVar3 & 0x40 | bVar16 & 0x81)
                   >> 1 | bVar3 & 0x80;
              *(byte *)((int)puVar30 + 3) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                    bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' |
                   *(byte *)((int)puVar30 + 3) & 1;
              iVar5 = iVar5 + -1;
              puVar29 = puVar30 + 1;
            } while (iVar5 != 0);
            puVar29 = (uint *)((int)puVar30 + 6);
            local_564 = (float)((int)local_564 + -1);
          } while (local_564 != 0.0);
          CVar10 = local_574[0x3dc8];
          local_564 = 0.0;
          this = local_574;
        }
      }
      if (CVar10 == (CWnd)0x13) {
        puVar29 = (uint *)((int)&DAT_00612648 + 2);
        local_564 = (float)(*(int *)(this + 0x3dd0) * 6);
        if (local_564 != 0.0) {
          do {
            iVar5 = 4;
            do {
              puVar30 = puVar29;
              uVar8 = *puVar30;
              local_56c = uVar8 >> 0x18;
              local_578 = (char *)(uVar8 >> 8);
              bVar17 = (byte)(uVar8 >> 0x10);
              bVar3 = (byte)uVar8;
              *(byte *)puVar30 =
                   (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 | bVar3 & 0x40)
                   >> 1 | bVar3 & 0x80;
              bVar16 = (byte)(uVar8 >> 0x18);
              *(byte *)((int)puVar30 + 1) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4 |
                    bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
              bVar3 = (byte)(uVar8 >> 8);
              *(byte *)((int)puVar30 + 2) =
                   (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                 bVar3 & 0x20 | bVar16 & 0x40) >> 1 | bVar3 & 0x40 | bVar16 & 0x81)
                   >> 1 | bVar3 & 0x80;
              *(byte *)((int)puVar30 + 3) =
                   ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4 |
                    bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' |
                   *(byte *)((int)puVar30 + 3) & 1;
              iVar5 = iVar5 + -1;
              puVar29 = puVar30 + 1;
            } while (iVar5 != 0);
            puVar29 = (uint *)((int)puVar30 + 6);
            local_564 = (float)((int)local_564 + -1);
          } while (local_564 != 0.0);
          CVar10 = local_574[0x3dc8];
          local_564 = 0.0;
          this = local_574;
          goto LAB_0040869a;
        }
      }
      else {
LAB_0040869a:
        if ((CVar10 == (CWnd)0x14) &&
           (uVar8 = *(int *)(this + 0x3dd0) * 0x78, local_56c = uVar8, uVar8 != 0)) {
          pbVar31 = (byte *)((int)&DAT_00612648 + 2);
          do {
            uVar21 = *(uint *)(pbVar31 + -2);
            local_56c = uVar21 >> 0x18;
            local_564 = (float)(uVar21 >> 8);
            bVar17 = (byte)(uVar21 >> 0x10);
            bVar3 = (byte)uVar21;
            pbVar31[-2] = (byte)((byte)((byte)(bVar17 >> 1 & 8 | bVar17 & 0x20 | bVar3 & 0x10) >> 1
                                        | bVar17 & 0x40 | bVar3 & 0x20) >> 1 | bVar17 & 0x81 |
                                bVar3 & 0x40) >> 1 | bVar3 & 0x80;
            bVar16 = (byte)(uVar21 >> 0x18);
            pbVar31[-1] = ((((bVar3 & 0xf8) * '\x02' | bVar17 & 8 | bVar3 & 4) * '\x02' | bVar17 & 4
                           | bVar3 & 2) * '\x02' | bVar17 & 2 | bVar3 & 1) * '\x02' | bVar17 & 1;
            bVar3 = (byte)(uVar21 >> 8);
            *pbVar31 = (byte)((byte)((byte)(bVar16 >> 1 & 8 | bVar16 & 0x20 | bVar3 & 0x10) >> 1 |
                                     bVar16 & 0x40 | bVar3 & 0x20) >> 1 | bVar3 & 0x40 |
                             bVar16 & 0x81) >> 1 | bVar3 & 0x80;
            pbVar31[1] = ((((bVar3 & 0xf8) * '\x02' | bVar16 & 8 | bVar3 & 4) * '\x02' | bVar16 & 4
                          | bVar3 & 2) * '\x02' | bVar16 & 2 | bVar3 & 1) * '\x02' | pbVar31[1] & 1;
            uVar8 = uVar8 - 1;
            this = local_574;
            pbVar31 = pbVar31 + 4;
          } while (uVar8 != 0);
        }
      }
      CFile::Write(local_61c,&DAT_00612648,*(uint *)(this + 0x3e04));
      pCVar20 = this + 0x3e70;
    }
    else {
      *(float *)(this + 0x3e1c) = *(float *)(this + 0x3e1c) - 1.0;
    }
    iVar5 = *(int *)(this + 0x1cc4);
    pcVar32 = Close_exref;
  } while (iVar5 == 2);
LAB_0040881b:
  if (iVar5 == 0) {
    cvDestroyAllWindows();
    (*pcVar32)();
    FUN_004014b0();
    cv::VideoCapture::release(local_644);
    CFile::Remove(local_584,(CAtlTransactionManager *)0x0);
    CWnd::SetDlgItemTextA(this,1000,"Decode Video");
    AfxMessageBox("Cancle the decoding!",0,0);
  }
LAB_004088d9:
  FUN_00401460();
  CFile::~CFile(local_630);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_57c);
  cv::VideoCapture::~VideoCapture(local_644);
  CFile::~CFile(local_61c);
LAB_00406225:
  cv::VideoCapture::~VideoCapture(local_5b8);
LAB_00406231:
  local_724[0] = Input_Decode_File_Name::vftable;
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_650);
  FUN_004010f0();
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>(local_58c);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_584);
  ATL::CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>::
  ~CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_>
            ((CStringT<char,StrTraitMFC_DLL<char,ATL::ChTraitsCRT<char>_>_> *)&local_588);
LAB_00406276:
  CFileDialog::~CFileDialog(local_4ec);
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)&stack0xfffffffc);
  return;
}

