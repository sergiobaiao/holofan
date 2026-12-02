
void FUN_00408920(char *param_1,u_short param_2)

{
  u_short uVar1;
  int iVar2;
  SOCKET s;
  ulong uVar3;
  int in_ECX;
  u_long local_2b8;
  char *local_2b4;
  timeval local_2b0;
  fd_set local_2a8;
  WSADATA local_1a0;
  uint local_c;
  
  local_c = DAT_00412014 ^ (uint)&local_2b8;
  local_2b4 = param_1;
  iVar2 = WSAStartup(0x202,&local_1a0);
  if (iVar2 == 0) {
    s = socket(2,1,6);
    *(SOCKET *)(in_ECX + 0xe4) = s;
    if (s != 0xffffffff) {
      local_2b8 = 1;
      ioctlsocket(s,-0x7ffb9982,&local_2b8);
      ((sockaddr *)(in_ECX + 0xd4))->sa_family = 2;
      uVar1 = htons(param_2);
      *(u_short *)(in_ECX + 0xd6) = uVar1;
      uVar3 = inet_addr(local_2b4);
      *(ulong *)(in_ECX + 0xd8) = uVar3;
      connect(*(SOCKET *)(in_ECX + 0xe4),(sockaddr *)(in_ECX + 0xd4),0x10);
      local_2a8.fd_array[0] = *(SOCKET *)(in_ECX + 0xe4);
      local_2a8.fd_count = 1;
      local_2b0.tv_sec = 0;
      local_2b0.tv_usec = 100000;
      iVar2 = select(0,(fd_set *)0x0,&local_2a8,(fd_set *)0x0,&local_2b0);
      if (0 < iVar2) {
        local_2b8 = 0;
        ioctlsocket(*(SOCKET *)(in_ECX + 0xe4),-0x7ffb9982,&local_2b8);
        send(*(SOCKET *)(in_ECX + 0xe4),"C0EEB7C9BAA3C0EEBDF9E5B7",0x18,0);
        __security_check_cookie(local_c ^ (uint)&local_2b8);
        return;
      }
      closesocket(*(SOCKET *)(in_ECX + 0xe4));
    }
  }
  __security_check_cookie(local_c ^ (uint)&local_2b8);
  return;
}

