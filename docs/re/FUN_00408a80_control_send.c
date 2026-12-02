
void FUN_00408a80(void *param_1,size_t param_2)

{
  int in_ECX;
  
  if (*(int *)(in_ECX + 0x1c80) != 0) {
    *(undefined8 *)(in_ECX + 0x1118) = 0x3943374245453043;
    *(undefined4 *)(in_ECX + 0x1120) = 0x33414142;
    *(char *)(in_ECX + 0x1124) = (char)((int)param_2 / 0x143);
    *(char *)(in_ECX + 0x1125) = (char)(((int)param_2 / 0x11) % 0x13) + 'c';
    *(char *)(in_ECX + 0x1126) = (char)(((int)param_2 % 0x143) % 0x11) + 'b';
    memcpy((void *)(in_ECX + 0x1127),param_1,param_2);
    *(undefined8 *)(param_2 + 0x1127 + in_ECX) = 0x3946444245453043;
    *(undefined4 *)(param_2 + 0x112f + in_ECX) = 0x37423545;
    send(*(SOCKET *)(in_ECX + 0xe4),(char *)(in_ECX + 0x1118),param_2 + 0x1b,0);
    return;
  }
  AfxMessageBox("Not connected to the device network,unable to operate!",0,0);
  return;
}

