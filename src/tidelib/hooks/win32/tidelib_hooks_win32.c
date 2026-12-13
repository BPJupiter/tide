// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "tidelib/hooks/win32/generated/tidelib_hooks_win32.meta.c"

////////////////////
// Socket Helpers

internal NET_Endpoint
tl_w32_endpoint_from_sockaddr(const SOCKADDR *addr)
{
    NET_Endpoint ep = {0};
    
    switch(addr->sa_family)
    {
        default:{}break;
        case AF_INET:
        {
            SOCKADDR_IN *in4 = (SOCKADDR_IN *)addr;
            ep.port = net_ntoh_u16(in4->sin_port);
            ep.kind = NET_EndpointKind_IPv4;
            ep.address.u32[3] = net_ntoh_u32(in4->sin_addr.S_un.S_addr); // our u128 address little-endian, so we store our u32 ipv4 portion in the top 32 bits.
        }break;
        case AF_INET6:
        {
            SOCKADDR_IN6 *in6 = (SOCKADDR_IN6 *)addr;
            ep.port = in6->sin6_port;
            ep.kind = NET_EndpointKind_IPv6;
            MemoryCopy(&ep.address, &in6->sin6_addr.u, 16);
        }break;
    }

    return ep;    
}

internal NET_Protocol
tl_w32_protocol_from_socket(SOCKET s)
{
    NET_Protocol result = 0;

    WSAPROTOCOL_INFO info = {0};
    int len = sizeof(info);

    getsockopt(s, SOL_SOCKET, SO_PROTOCOL_INFO, (char *)&info, &len);

    result = (NET_Protocol_TCP * (info.iProtocol == IPPROTO_TCP) |
              NET_Protocol_UDP * (info.iProtocol == IPPROTO_UDP));
    return result;
}

/////////////////////////
// System Function Hooks

internal BOOL
tl_w32_hook__CreateProcessA(LPCSTR lpApplicationName, LPSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCSTR lpCurrentDirectory, LPSTARTUPINFOA lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    BOOL result = tl_w32_true__CreateProcessA(lpApplicationName, lpCommandLine,
                                              lpProcessAttributes, lpThreadAttributes,
                                              bInheritHandles, dwCreationFlags,
                                              lpEnvironment, lpCurrentDirectory,
                                              lpStartupInfo, lpProcessInformation);
    return result;
}

internal BOOL
tl_w32_hook__CreateProcessW(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    BOOL result = tl_w32_true__CreateProcessW(lpApplicationName, lpCommandLine,
                                              lpProcessAttributes, lpThreadAttributes,
                                              bInheritHandles, dwCreationFlags,
                                              lpEnvironment, lpCurrentDirectory,
                                              lpStartupInfo, lpProcessInformation);
    return result;
}

internal BOOL
tl_w32_hook__CreateProcessAsUserA(HANDLE hToken, LPCSTR lpApplicationName, LPSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCSTR lpCurrentDirectory, LPSTARTUPINFOA lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    BOOL result = tl_w32_true__CreateProcessAsUserA(hToken, lpApplicationName, lpCommandLine,
                                                    lpProcessAttributes, lpThreadAttributes,
                                                    bInheritHandles, dwCreationFlags,
                                                    lpEnvironment, lpCurrentDirectory,
                                                    lpStartupInfo, lpProcessInformation);
    return result;
}

internal BOOL
tl_w32_hook__CreateProcessAsUserW(HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    BOOL result = tl_w32_true__CreateProcessAsUserW(hToken, lpApplicationName, lpCommandLine,
                                                    lpProcessAttributes, lpThreadAttributes,
                                                    bInheritHandles, dwCreationFlags,
                                                    lpEnvironment, lpCurrentDirectory,
                                                    lpStartupInfo, lpProcessInformation);
    return result;
}

internal BOOL
tl_w32_hook__CreateProcessWithLogonW(LPCWSTR lpUsername, LPCWSTR lpDomain, LPCWSTR lpPassword, DWORD dwLogonFlags, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    BOOL result = tl_w32_true__CreateProcessWithLogonW(lpUsername, lpDomain, lpPassword, dwLogonFlags,
                                                       lpApplicationName, lpCommandLine, dwCreationFlags,
                                                       lpEnvironment, lpCurrentDirectory,
                                                       lpStartupInfo, lpProcessInformation);
    return result;
}

internal BOOL
tl_w32_hook__CreateProcessWithTokenW(HANDLE hToken, DWORD dwLogonFlags, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    BOOL result = tl_w32_true__CreateProcessWithTokenW(hToken, dwLogonFlags,
                                                       lpApplicationName, lpCommandLine, dwCreationFlags,
                                                       lpEnvironment, lpCurrentDirectory,
                                                       lpStartupInfo, lpProcessInformation);
    return result;
}


/////////////////////////
// Network Function Hooks

internal int
tl_w32_hook__send(SOCKET s, const char *buf, int len, int flags)
{
    // HACK(fbt): this was to fix a bug where when an injected process spawned a new thread, hooks in that threads
    // would attempt to access thread_static context that was now uninitialised as the context is allocated on the heap.
    // This would cause the program to crash.
    // This hack is quite verbose as it must occur within the preamble of every hooked function, as that function
    // may be the first hooked function to be called within a newly spawned thread. A longer term solution to this
    // problem would be to hook the thread creation functions (as I have doubts about the viability of hooking Nt kernel functions)
    // to initialise our custom thread context within every newly spawned thread.
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    event.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
 
    // store payload information
    String8 buffer = str8((u8 *)buf, len);
    //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: strings don't work in shared memory

    // call into core
    // @Cleanup: given how ubiquitous this is proving to be, we can probably factor it into a small helper function.
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__sendto(SOCKET s, const char *buf, int len, int flags, const SOCKADDR *to, int tolen)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    MemoryZeroStruct(&event.source_endpoint);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)to);

    // store payload information
    String8 buffer = str8((u8 *)buf, len);
    //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__WSASend(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    event.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);

    // store payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__WSASendTo(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, const SOCKADDR *lpTo, int iToLen, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);

    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    MemoryZeroStruct(&event.source_endpoint);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)lpTo);

    // store payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__recv(SOCKET s, char *buf, int len, int flags)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    event.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);

    // extract payload information
    String8 buffer = str8(buf, len);
    //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__recvfrom(SOCKET s, char *buf, int len, int flags, SOCKADDR *from, int *fromlen)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    event.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    MemoryZeroStruct(&event.target_endpoint);

    // extract payload information
    String8 buffer = str8(buf, len);
    //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__WSARecv(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);

    // grab event identifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    event.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);

    // extract payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

internal int
tl_w32_hook__WSARecvFrom(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, SOCKADDR *lpFrom, LPINT lpFromLen, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);

    // grab event indentifiers
    M_Event event = {0};
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    event.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    MemoryZeroStruct(&event.target_endpoint);

    // extract payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}
