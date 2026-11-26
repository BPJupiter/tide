// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "tidelib/shim/win32/generated/tidelib_shim_win32.meta.c"

/////////////////////////
// OS Hook Definitions

internal int
tl_w32_send_os_hook(SOCKET s, const char *buf, int len, int flags)
{
    Temp scratch = scratch_begin(0, 0);

    sh_message(0, s("'send' proc intercepted."), str8f(scratch.arena, "Sending %I64u bytes!", len));
    
    scratch_end(scratch);
    return tl_w32_send_os_true(s, buf, len, flags);
}

internal int
tl_w32_sendto_os_hook(SOCKET s, const char *buf, int len, int flags, const struct sockaddr *to, int tolen)
{
}

internal int
tl_w32_WSASend_os_hook(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
}

internal int
tl_w32_recv_os_hook(SOCKET s, char *buf, int len, int flags)
{
    Temp scratch = scratch_begin(0, 0);

    int result = tl_w32_recv_os_true(s, buf, len, flags);
    sh_message(0, s("'recv' proc intercepted."), str8f(scratch.arena, "Received %I64u bytes!", result));

    scratch_end(scratch);
    return result;
}

internal int
tl_w32_recvfrom_os_hook(SOCKET s, char *buf, int len, int flags, struct sockaddr *from, int *fromlen)
{
}

internal int
tl_w32_WSARecv_os_hook(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutin)
{
}

