// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "tidelib/hooks/win32/generated/tidelib_hooks_win32.meta.c"

////////////////////
// Socket Helpers

internal NET_Endpoint
tl_w32_endpoint_from_sockaddr(SOCKADDR *addr)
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

/////////////////////////
// Hook, Pack, and Call Into Core Functions

internal int
tl_w32_hook__send(SOCKET s, const char *buf, int len, int flags)
{
    // grab bundle identifiers
    TL_Request_Bundle request = {0};
    request.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    request.protocol = NET_Protocol_TCP;

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    request.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    request.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
 
    // store payload information
    request.payload.str  = (char *)buf; // @Cleanup: const handling to avoid UB? Also, research whether such UB is material or not.
    request.payload.size = len;

    // flags field unused.

    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[request.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](request);

    return result;
}

internal int
tl_w32_hook__sendto(SOCKET s, const char *buf, int len, int flags, const struct sockaddr *to, int tolen)
{
    // grab bundle identifiers
    TL_Request_Bundle request = {0};
    request.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    request.protocol = NET_Protocol_TCP;

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    request.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    request.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)to);

    // store payload information
    request.payload.str  = (char *)buf; // @Cleanup: const handling
    request.payload.size = len;

    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[request.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](request);

    return result;
}

internal int
tl_w32_hook__WSASend(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesSent, DWORD dwFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
}

internal int
tl_w32_hook__recv(SOCKET s, char *buf, int len, int flags)
{
    // grab bundle identifiers
    TL_Request_Bundle request = {0};
    request.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    request.protocol = NET_Protocol_TCP;

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    request.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    err = getpeername(s, (SOCKADDR *)&addr, &namelen);
    request.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
     
    request.payload.str  = buf;
    request.payload.size = len;

    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[request.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](request);

    return result;
}

internal int
tl_w32_hook__recvfrom(SOCKET s, char *buf, int len, int flags, struct sockaddr *from, int *fromlen)
{
    // grab bundle identifiers
    TL_Request_Bundle request = {0};
    request.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    request.protocol = NET_Protocol_TCP;

    // extract endpoint information
    SOCKADDR_STORAGE addr = {0};
    int namelen = sizeof(addr);
    int err = getsockname(s, (SOCKADDR *)&addr, &namelen);
    request.source_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)&addr);
    // target endpoint can only be known during postprocessing...

    // same with payload...

    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[request.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](request);

    return result;
}

internal int
tl_w32_hook__WSARecv(SOCKET s, LPWSABUF lpBuffers, DWORD dwBufferCount, LPDWORD lpNumberOfBytesRecvd, LPDWORD lpFlags, LPWSAOVERLAPPED lpOverlapped, LPWSAOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine)
{
}
