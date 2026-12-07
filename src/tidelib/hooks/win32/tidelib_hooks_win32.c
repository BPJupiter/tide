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
// Hook, Pack, and Call Into Core Functions

internal int
tl_w32_hook__send(SOCKET s, const char *buf, int len, int flags)
{
    // HACK(fbt): this was to fix a bug where when an injected process spawned a new thread, hooks in that threads
    // would attempt to access thread_static context that was now uninitialised as the context is allocated on the heap.
    // This would cause the program to crash.
    // This hack is quite verbose as it must occur within the preamble of every hooked function, as that function
    // may be the first hooked function to be called within a newly spawned thread. A longer term solution to this
    // problem would be to hook NtCreateThreadEx (and NtCreateThread for posterity) to initialise our custom thread context
    // within every newly spawned thread. I'm not doing that now as I would like to minimise having to muck with undocumented
    // kernel functions. It might be worth adding a layer in win32/ that predeclares a bunch of the undocumented kernel structures
    // to make that process easier when I do have to do it.
    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }
    Temp scratch = scratch_begin(0, 0);
    
    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    bundle.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    bundle.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
 
    // store payload information
    String8 buffer = str8((u8 *)buf, len);
    str8_list_push(scratch.arena, &bundle.payloads, buffer);

    // call into core
    // @Cleanup: given how ubiquitous this is proving to be, we can probably factor it into a small helper function.
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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
    
    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    MemoryZeroStruct(&bundle.source_endpoint);
    bundle.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)to);

    // store payload information
    String8 buffer = str8((u8 *)buf, len);
    str8_list_push(scratch.arena, &bundle.payloads, buffer);

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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
    
    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    bundle.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    bundle.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);

    // store payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        str8_list_push(scratch.arena, &bundle.payloads, buffer);
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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

    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    MemoryZeroStruct(&bundle.source_endpoint);
    bundle.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)lpTo);

    // store payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        str8_list_push(scratch.arena, &bundle.payloads, buffer);
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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
    
    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    bundle.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    bundle.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);

    // extract payload information
    String8 buffer = str8(buf, len);
    str8_list_push(scratch.arena, &bundle.payloads, buffer);

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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
    
    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    bundle.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    MemoryZeroStruct(&bundle.target_endpoint);

    // extract payload information
    String8 buffer = str8(buf, len);
    str8_list_push(scratch.arena, &bundle.payloads, buffer);

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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

    // grab bundle identifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    bundle.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    bundle.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);

    // extract payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        str8_list_push(scratch.arena, &bundle.payloads, buffer);
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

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

    // grab bundle indentifiers
    TL_Request_Bundle bundle = {0};
    bundle.socket = (u64)s;
    bundle.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    bundle.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    bundle.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    MemoryZeroStruct(&bundle.target_endpoint);

    // extract payload information
    for(u64 i = 0; i < dwBufferCount; i += 1)
    {
        String8 buffer = str8(lpBuffers[i].buf, lpBuffers[i].len);
        str8_list_push(scratch.arena, &bundle.payloads, buffer);
    }

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[bundle.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&bundle);

    // return to program
    scratch_end(scratch);
    return result;
}
