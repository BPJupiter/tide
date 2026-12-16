// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

#ifndef TIDELIB_HOOKS_WIN32_META_H
#define TIDELIB_HOOKS_WIN32_META_H

#define TL_FunctionHook_XList \
X(tl_w32_true__send, tl_w32_hook__send)\
X(tl_w32_true__sendto, tl_w32_hook__sendto)\
X(tl_w32_true__WSASend, tl_w32_hook__WSASend)\
X(tl_w32_true__WSASendTo, tl_w32_hook__WSASendTo)\
X(tl_w32_true__recv, tl_w32_hook__recv)\
X(tl_w32_true__recvfrom, tl_w32_hook__recvfrom)\
X(tl_w32_true__WSARecv, tl_w32_hook__WSARecv)\
X(tl_w32_true__WSARecvFrom, tl_w32_hook__WSARecvFrom)\
X(tl_w32_true__getaddrinfo, tl_w32_hook__getaddrinfo)\
X(tl_w32_true__GetAddrInfoW, tl_w32_hook__GetAddrInfoW)\
X(tl_w32_true__GetAddrInfoExA, tl_w32_hook__GetAddrInfoExA)\
X(tl_w32_true__GetAddrInfoExW, tl_w32_hook__GetAddrInfoExW)\
X(tl_w32_true__CreateProcessA, tl_w32_hook__CreateProcessA)\
X(tl_w32_true__CreateProcessW, tl_w32_hook__CreateProcessW)\
X(tl_w32_true__CreateProcessAsUserA, tl_w32_hook__CreateProcessAsUserA)\
X(tl_w32_true__CreateProcessAsUserW, tl_w32_hook__CreateProcessAsUserW)\
X(tl_w32_true__CreateProcessWithLogonW, tl_w32_hook__CreateProcessWithLogonW)\
X(tl_w32_true__CreateProcessWithTokenW, tl_w32_hook__CreateProcessWithTokenW)\
X(tl_w32_true__CreateThread, tl_w32_hook__CreateThread)\
X(tl_w32_true__CreateRemoteThread, tl_w32_hook__CreateRemoteThread)\
X(tl_w32_true__CreateRemoteThreadEx, tl_w32_hook__CreateRemoteThreadEx)\

global W32_send_Type *tl_w32_true__send = send;
global W32_sendto_Type *tl_w32_true__sendto = sendto;
global W32_WSASend_Type *tl_w32_true__WSASend = WSASend;
global W32_WSASendTo_Type *tl_w32_true__WSASendTo = WSASendTo;
global W32_recv_Type *tl_w32_true__recv = recv;
global W32_recvfrom_Type *tl_w32_true__recvfrom = recvfrom;
global W32_WSARecv_Type *tl_w32_true__WSARecv = WSARecv;
global W32_WSARecvFrom_Type *tl_w32_true__WSARecvFrom = WSARecvFrom;
global W32_getaddrinfo_Type *tl_w32_true__getaddrinfo = getaddrinfo;
global W32_GetAddrInfoW_Type *tl_w32_true__GetAddrInfoW = GetAddrInfoW;
global W32_GetAddrInfoExA_Type *tl_w32_true__GetAddrInfoExA = GetAddrInfoExA;
global W32_GetAddrInfoExW_Type *tl_w32_true__GetAddrInfoExW = GetAddrInfoExW;
global W32_CreateProcessA_Type *tl_w32_true__CreateProcessA = CreateProcessA;
global W32_CreateProcessW_Type *tl_w32_true__CreateProcessW = CreateProcessW;
global W32_CreateProcessAsUserA_Type *tl_w32_true__CreateProcessAsUserA = CreateProcessAsUserA;
global W32_CreateProcessAsUserW_Type *tl_w32_true__CreateProcessAsUserW = CreateProcessAsUserW;
global W32_CreateProcessWithLogonW_Type *tl_w32_true__CreateProcessWithLogonW = CreateProcessWithLogonW;
global W32_CreateProcessWithTokenW_Type *tl_w32_true__CreateProcessWithTokenW = CreateProcessWithTokenW;
global W32_CreateThread_Type *tl_w32_true__CreateThread = CreateThread;
global W32_CreateRemoteThread_Type *tl_w32_true__CreateRemoteThread = CreateRemoteThread;
global W32_CreateRemoteThreadEx_Type *tl_w32_true__CreateRemoteThreadEx = CreateRemoteThreadEx;
internal int tl_w32_hook__send(SOCKET s, const char *buf, int len, int flags);
internal int tl_w32_hook__sendto(SOCKET s, const char *buf, int len, int flags, const SOCKADDR *to, int tolen);
internal int tl_w32_hook__WSASend(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal int tl_w32_hook__WSASendTo(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, const SOCKADDR *lpTo, int iToLen, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal int tl_w32_hook__recv(SOCKET s, char *buf, int len, int flags);
internal int tl_w32_hook__recvfrom(SOCKET s, char *buf, int len, int flags, SOCKADDR *from, int *fromlen);
internal int tl_w32_hook__WSARecv(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal int tl_w32_hook__WSARecvFrom(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, SOCKADDR *lpFrom, LPINT lpFromLen, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine);
internal INT tl_w32_hook__getaddrinfo(PCSTR pNodeName, PCSTR pServiceName, const ADDRINFOA *pHints, PADDRINFOA *ppResult);
internal INT tl_w32_hook__GetAddrInfoW(PCWSTR pNodeName, PCWSTR pServiceName, const ADDRINFOW *pHints, PADDRINFOW *ppResult);
internal INT tl_w32_hook__GetAddrInfoExA(PCSTR pName, PCSTR pServiceName, DWORD dwNameSpace, LPGUID lpNspId, const ADDRINFOEXA *hints, PADDRINFOEXA *ppResult, struct timeval *timeout, LPOVERLAPPED lpOverlapped, LPLOOKUPSERVICE_COMPLETION_ROUTINE lpCompletionRoutine, LPHANDLE lpNameHandle);
internal INT tl_w32_hook__GetAddrInfoExW(PCWSTR pName, PCWSTR pServiceName, DWORD dwNameSpace, LPGUID lpNspId, const ADDRINFOEXW *hints, PADDRINFOEXW *ppResult, struct timeval *timeout, LPOVERLAPPED lpOverlapped, LPLOOKUPSERVICE_COMPLETION_ROUTINE lpCompletionRoutine, LPHANDLE lpNameHandle);
internal BOOL tl_w32_hook__CreateProcessA(LPCSTR lpApplicationName, LPSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCSTR lpCurrentDirectory, LPSTARTUPINFOA lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
internal BOOL tl_w32_hook__CreateProcessW(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
internal BOOL tl_w32_hook__CreateProcessAsUserA(HANDLE hToken, LPCSTR lpApplicationName, LPSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCSTR lpCurrentDirectory, LPSTARTUPINFOA lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
internal BOOL tl_w32_hook__CreateProcessAsUserW(HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
internal BOOL tl_w32_hook__CreateProcessWithLogonW(LPCWSTR lpUsername, LPCWSTR lpDomain, LPCWSTR lpPassword, DWORD dwLogonFlags, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
internal BOOL tl_w32_hook__CreateProcessWithTokenW(HANDLE hToken, DWORD dwLogonFlags, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation);
internal HANDLE tl_w32_hook__CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);
internal HANDLE tl_w32_hook__CreateRemoteThread(HANDLE hProcess, LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);
internal HANDLE tl_w32_hook__CreateRemoteThreadEx(HANDLE hProcess, LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList, LPDWORD lpThreadId);
internal M_NetworkFunctionKind tl_w32_network_function_kind_from_hook(String8 hook_name);
#endif // TIDELIB_HOOKS_WIN32_META_H
