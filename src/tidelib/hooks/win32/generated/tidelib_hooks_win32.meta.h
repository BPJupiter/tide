// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

#ifndef TIDELIB_HOOKS_WIN32_META_H
#define TIDELIB_HOOKS_WIN32_META_H

#define TL_NetworkFunctionHook_XList \
X(tl_w32_true__send, tl_w32_hook__send)\
X(tl_w32_true__sendto, tl_w32_hook__sendto)\
X(tl_w32_true__WSASend, tl_w32_hook__WSASend)\
X(tl_w32_true__WSASendTo, tl_w32_hook__WSASendTo)\
X(tl_w32_true__recv, tl_w32_hook__recv)\
X(tl_w32_true__recvfrom, tl_w32_hook__recvfrom)\
X(tl_w32_true__WSARecv, tl_w32_hook__WSARecv)\
X(tl_w32_true__WSARecvFrom, tl_w32_hook__WSARecvFrom)\

global W32_send_Type *tl_w32_true__send = send;
global W32_sendto_Type *tl_w32_true__sendto = sendto;
global W32_WSASend_Type *tl_w32_true__WSASend = WSASend;
global W32_WSASendTo_Type *tl_w32_true__WSASendTo = WSASendTo;
global W32_recv_Type *tl_w32_true__recv = recv;
global W32_recvfrom_Type *tl_w32_true__recvfrom = recvfrom;
global W32_WSARecv_Type *tl_w32_true__WSARecv = WSARecv;
global W32_WSARecvFrom_Type *tl_w32_true__WSARecvFrom = WSARecvFrom;
internal int tl_w32_hook__send(SOCKET s, const char *buf, int len, int flags);
internal int tl_w32_hook__sendto(SOCKET s, const char *buf, int len, int flags, const SOCKADDR *to, int tolen);
internal int tl_w32_hook__WSASend(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal int tl_w32_hook__WSASendTo(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, const SOCKADDR *lpTo, int iToLen, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal int tl_w32_hook__recv(SOCKET s, char *buf, int len, int flags);
internal int tl_w32_hook__recvfrom(SOCKET s, char *buf, int len, int flags, SOCKADDR *from, int *fromlen);
internal int tl_w32_hook__WSARecv(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal int tl_w32_hook__WSARecvFrom(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, SOCKADDR *lpFrom, LPINT lpFromLen, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal TL_NetworkFunctionKind tl_w32_network_function_kind_from_hook(String8 hook_name);
#endif // TIDELIB_HOOKS_WIN32_META_H
