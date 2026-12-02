
void FUN_00402b60(void)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  int *piVar3;
  
  switch(*(undefined1 *)(in_ECX + 0x3dc8)) {
  case 0:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x80;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x400;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x180;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x10;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x2f;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x30;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x30;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x60;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x90;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3df4) = 0xf0;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x120;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x150;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x60000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x60000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 1:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x3fc;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x1b0;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x12;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x35;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x36;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x36;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x6c;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xa2;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xd8;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x10e;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x144;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x17a;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x6b940;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x6b940;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 2:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dd0) = 700;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x240;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x18;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x47;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xd8;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x120;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x168;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x1b0;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x1f8;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x62700;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x62700;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 3:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0xe0;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x480;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x2a0;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x1c;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x53;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x54;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x54;
    *(undefined4 *)(in_ECX + 0x3de8) = 0xa8;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xfc;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x150;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x1a4;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x1f8;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x24c;
    *(undefined4 *)(in_ECX + 0x3e00) = 0xbd000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xbd000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0x9e7c0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 4:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x100;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x3fc;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x300;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x20;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x5f;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x60;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x60;
    *(undefined4 *)(in_ECX + 0x3de8) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x120;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x180;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x1e0;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x240;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x2a0;
    *(undefined4 *)(in_ECX + 0x3e00) = 0xbf400;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xbf400;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0xa0800;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 5:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x3fc;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x1b0;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x12;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x35;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x36;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x36;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x6c;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xa2;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xd8;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x10e;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x144;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x17a;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x6b940;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x6b940;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 6:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x50;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0xf0;
    *(undefined4 *)(in_ECX + 0x3dd8) = 10;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x1d;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x1e;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x1e;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x3c;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x5a;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x78;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x96;
    *(undefined4 *)(in_ECX + 0x3df8) = 0xb4;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0xd2;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x1e000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x1e000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 7:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x88;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x400;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x198;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x11;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x32;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x33;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x33;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x66;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x99;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xcc;
    *(undefined4 *)(in_ECX + 0x3df4) = 0xff;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x132;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x165;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x66000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x66000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 8:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x80;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x400;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x180;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x10;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x2f;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x30;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x30;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x60;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x90;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3df4) = 0xf0;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x120;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x150;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x60000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x60000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 9:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x100;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x3fc;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x300;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x20;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x5f;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x60;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x60;
    *(undefined4 *)(in_ECX + 0x3de8) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x120;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x180;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x1e0;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x240;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x2a0;
    *(undefined4 *)(in_ECX + 0x3e00) = 0xbf400;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xbf400;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0xa0800;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 10:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x480;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x240;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x18;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x47;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xd8;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x120;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x168;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x1b0;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x1f8;
    *(undefined4 *)(in_ECX + 0x3e00) = 0xa2000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xa2000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0x66600;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0xb:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41000000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 0;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x40;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dd8) = 8;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x17;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x18;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x18;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x30;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x48;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x60;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x78;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0xa8;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x18000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x12000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = (iVar1 / 3) * 4;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0xc:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 0;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x70;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0xfc;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0xe;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x29;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x2a;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x2a;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x54;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x7e;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xa8;
    *(undefined4 *)(in_ECX + 0x3df4) = 0xd2;
    *(undefined4 *)(in_ECX + 0x3df8) = 0xfc;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x126;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x2a000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x1f800;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = (iVar1 / 3) * 4;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0xd:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x70;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x150;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0xe;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x29;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x2a;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x2a;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x54;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x7e;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xa8;
    *(undefined4 *)(in_ECX + 0x3df4) = 0xd2;
    *(undefined4 *)(in_ECX + 0x3df8) = 0xfc;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x126;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x2a000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x2a000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0xe:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x600;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x240;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x18;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x47;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xd8;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x120;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x168;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x1b0;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x1f8;
    *(undefined4 *)(in_ECX + 0x3e00) = 0xd8000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xd8000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0xb5200;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0xf:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 0;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x80;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x120;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x10;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x2f;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x30;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x30;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x60;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x90;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3df4) = 0xf0;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x120;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x150;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x30000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x24000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = (iVar1 / 3) * 4;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0x10:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x40;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dd8) = 8;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x17;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x18;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x18;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x30;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x48;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x60;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x78;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0xa8;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x18000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x18000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0x11:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0xc0;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x480;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x240;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x18;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x47;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x48;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xd8;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x120;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x168;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x1b0;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x1f8;
    *(undefined4 *)(in_ECX + 0x3e00) = 0xa2000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xa2000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0x66600;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0x12:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x30;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x90;
    *(undefined4 *)(in_ECX + 0x3dd8) = 6;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x11;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x12;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x12;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x24;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x36;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x48;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x5a;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x6c;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x7e;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x12000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x12000;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0x13:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41000000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 0;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0x30;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x200;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x6c;
    *(undefined4 *)(in_ECX + 0x3dd8) = 6;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x11;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x12;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x12;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x24;
    *(undefined4 *)(in_ECX + 0x3dec) = 0x36;
    *(undefined4 *)(in_ECX + 0x3df0) = 0x48;
    *(undefined4 *)(in_ECX + 0x3df4) = 0x5a;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x6c;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x7e;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x12000;
    *(undefined4 *)(in_ECX + 0x3e04) = 0xd800;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = (iVar1 / 3) * 4;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
    return;
  case 0x14:
    *(undefined4 *)(in_ECX + 0x3e10) = 0x41400000;
    *(undefined1 *)(in_ECX + 0x3dc9) = 1;
    iVar2 = 0;
    *(undefined4 *)(in_ECX + 0x3dcc) = 0xa0;
    *(undefined4 *)(in_ECX + 0x3dd0) = 0x438;
    *(undefined4 *)(in_ECX + 0x3dd4) = 0x1e0;
    *(undefined4 *)(in_ECX + 0x3dd8) = 0x14;
    *(undefined4 *)(in_ECX + 0x3ddc) = 0x3b;
    *(undefined4 *)(in_ECX + 0x3de0) = 0x3c;
    *(undefined4 *)(in_ECX + 0x3de4) = 0x3c;
    *(undefined4 *)(in_ECX + 0x3de8) = 0x78;
    *(undefined4 *)(in_ECX + 0x3dec) = 0xb4;
    *(undefined4 *)(in_ECX + 0x3df0) = 0xf0;
    *(undefined4 *)(in_ECX + 0x3df4) = 300;
    *(undefined4 *)(in_ECX + 0x3df8) = 0x168;
    *(undefined4 *)(in_ECX + 0x3dfc) = 0x1a4;
    *(undefined4 *)(in_ECX + 0x3e00) = 0x7e900;
    *(undefined4 *)(in_ECX + 0x3e04) = 0x7e900;
    *(undefined4 *)(in_ECX + 0x3e08) = 0;
    *(undefined4 *)(in_ECX + 0x3e0c) = 0;
    piVar3 = (int *)(in_ECX + 0x1dc8);
    do {
      iVar1 = *(int *)(in_ECX + 0x3dd4) * iVar2;
      iVar2 = iVar2 + 1;
      *piVar3 = iVar1;
      piVar3 = piVar3 + 1;
    } while (iVar2 < *(int *)(in_ECX + 0x3dd0));
  }
  return;
}

