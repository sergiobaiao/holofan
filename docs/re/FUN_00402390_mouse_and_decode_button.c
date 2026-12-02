/* Ghidra 12.1.4 via REA, @Windows app(V13.0).exe sha256 9a5476c4...51d7e. Verbatim except comments. */

/* cv::setMouseCallback handler for the decode preview window (registered in FUN_00402420).
   param_1=event, param_2=x, param_3=y (preview-canvas pixels), param_4=flags.
   DAT_00712648 = dragging flag, DAT_0071265c = cx, DAT_00712658 = cy, DAT_00712664 = r, DAT_00712660 = r_max */
void FUN_00402390(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  int iVar1;
  if (param_1 == 1) {            /* EVENT_LBUTTONDOWN */
    DAT_00712648 = '\x01';
    DAT_0071265c = param_2;
    DAT_00712658 = param_3;
    return;
  }
  if (param_1 == 0) {            /* EVENT_MOUSEMOVE */
    if (DAT_00712648 != '\0') {
      DAT_00712658 = param_3;
      DAT_0071265c = param_2;
      return;
    }
  }
  else if (param_1 == 4) {       /* EVENT_LBUTTONUP */
    if (DAT_00712648 != '\0') {
      DAT_00712648 = '\0';
      DAT_00712658 = param_3;
      DAT_0071265c = param_2;
      return;
    }
  }
  else if (param_1 == 10) {      /* EVENT_MOUSEWHEEL */
    iVar1 = cv::getMouseWheelDelta(param_4);
    if (iVar1 < 1) {
      DAT_00712664 = DAT_00712664 + -5;
      if (DAT_00712664 < 0x5a) {
        DAT_00712664 = 0x5a;
      }
    }
    else {
      DAT_00712664 = DAT_00712664 + 5;
      if (DAT_00712660 < DAT_00712664) {
        DAT_00712664 = DAT_00712660;
        return;
      }
    }
  }
  return;
}

/* "Decode Video" button (control 1000): 0 -> 1 (start preview thread FUN_00408ee0, re-init circle),
   1 -> 2 ("Start decoding" pressed: decode loop begins), 2 -> 0 (stop/cancel). */
void FUN_00408e30(void)
{
  int iVar1;
  CWnd *in_ECX;
  iVar1 = *(int *)(in_ECX + 0x1cc4);
  if (iVar1 == 0) {
    in_ECX[0x3ee1] = (CWnd)0x1;
    AfxBeginThread(FUN_00408ee0,in_ECX,2,0,0,(_SECURITY_ATTRIBUTES *)0x0);
    *(undefined4 *)(in_ECX + 0x1cc4) = 1;
    CWnd::SetDlgItemTextA(in_ECX,1000,"Start decoding");
    return;
  }
  if (iVar1 == 1) {
    *(undefined4 *)(in_ECX + 0x1cc4) = 2;
    CWnd::SetDlgItemTextA(in_ECX,1000,"Stop decoding");
    return;
  }
  if (iVar1 == 2) {
    *(undefined4 *)(in_ECX + 0x1cc4) = 0;
    CWnd::SetDlgItemTextA(in_ECX,1000,"Decode Video");
  }
  return;
}
