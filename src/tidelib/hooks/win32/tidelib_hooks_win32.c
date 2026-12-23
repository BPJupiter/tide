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

// Process Creation

internal BOOL
tl_w32_hook__CreateProcessA(LPCSTR lpApplicationName, LPSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCSTR lpCurrentDirectory, LPSTARTUPINFOA lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    Temp scratch = scratch_begin(0, 0);

    // append lpCommandLine with tide attribtues
    String8 new_command_line = tl_append_command_line_with_tide_attributes(scratch.arena, str8_cstring(lpCommandLine));

    // create suspended process
    bool32 is_process_already_suspended = dwCreationFlags & CREATE_SUSPENDED;
    dwCreationFlags |= CREATE_SUSPENDED;
    BOOL result1 = tl_w32_true__CreateProcessA(lpApplicationName, (LPSTR)new_command_line.str,
                                               lpProcessAttributes, lpThreadAttributes,
                                               bInheritHandles, dwCreationFlags,
                                               lpEnvironment, lpCurrentDirectory,
                                               lpStartupInfo, lpProcessInformation);
    Rich_Process process = {0};
    w32_rich_process_from_process_information(&process, lpProcessInformation);

    // update suspended process' image with our dll
    bool32 result2 = hk_update_process_with_dll(process, 0, tl_state->dll);

    // resume process if not already suspended
    if(!is_process_already_suspended)
    {
        DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    }
    
    scratch_end(scratch);
    return result1 && result2;
}

internal BOOL
tl_w32_hook__CreateProcessW(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    Temp scratch = scratch_begin(0, 0);

    // append lpCommandLine with tide attributes
    String8  new_command_line8  = tl_append_command_line_with_tide_attributes(scratch.arena, str8_from_16(scratch.arena, str16_cstring(lpCommandLine)));
    String16 new_command_line16 = str16_from_8(scratch.arena, new_command_line8);

    // create suspended process
    bool32 is_process_already_suspended = dwCreationFlags & CREATE_SUSPENDED;
    dwCreationFlags |= CREATE_SUSPENDED;
    BOOL result1 = tl_w32_true__CreateProcessW(lpApplicationName, (LPWSTR)new_command_line16.str,
                                               lpProcessAttributes, lpThreadAttributes,
                                               bInheritHandles, dwCreationFlags,
                                               lpEnvironment, lpCurrentDirectory,
                                               lpStartupInfo, lpProcessInformation);
    Rich_Process process = {0};
    w32_rich_process_from_process_information(&process, lpProcessInformation);

    // update suspended process' image with our dll
    bool32 result2 = hk_update_process_with_dll(process, 0, tl_state->dll);

    // resume process execution if not already suspended
    if(!is_process_already_suspended)
    {
        DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    }

    scratch_end(scratch);
    return result1 && result2;
}

internal BOOL
tl_w32_hook__CreateProcessAsUserA(HANDLE hToken, LPCSTR lpApplicationName, LPSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCSTR lpCurrentDirectory, LPSTARTUPINFOA lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    Temp scratch = scratch_begin(0, 0);

    // append lpCommandLine with tide attributes
    String8 new_command_line = tl_append_command_line_with_tide_attributes(scratch.arena, str8_cstring(lpCommandLine));

    // create suspended process
    bool32 is_process_already_suspended = dwCreationFlags & CREATE_SUSPENDED;
    dwCreationFlags |= CREATE_SUSPENDED;
    BOOL result1 = tl_w32_true__CreateProcessAsUserA(hToken, lpApplicationName, (LPSTR)new_command_line.str,
                                                     lpProcessAttributes, lpThreadAttributes,
                                                     bInheritHandles, dwCreationFlags,
                                                     lpEnvironment, lpCurrentDirectory,
                                                     lpStartupInfo, lpProcessInformation);

    Rich_Process process = {0};
    w32_rich_process_from_process_information(&process, lpProcessInformation);

    // update suspended process' image with our dll
    bool32 result2 = hk_update_process_with_dll(process, 0, tl_state->dll);

    // resume process execution if not already suspended
    if(!is_process_already_suspended)
    {
        DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    }
    
    scratch_end(scratch);
    return result1 && result2;
}

internal BOOL
tl_w32_hook__CreateProcessAsUserW(HANDLE hToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    Temp scratch = scratch_begin(0, 0);

    // append lpCommandLine with tide attributes
    String8  new_command_line8  = tl_append_command_line_with_tide_attributes(scratch.arena, str8_from_16(scratch.arena, str16_cstring(lpCommandLine)));
    String16 new_command_line16 = str16_from_8(scratch.arena, new_command_line8);

    // create suspended process
    bool32 is_process_already_suspended = dwCreationFlags & CREATE_SUSPENDED;
    dwCreationFlags |= CREATE_SUSPENDED;
    BOOL result1 = tl_w32_true__CreateProcessAsUserW(hToken, lpApplicationName, (LPWSTR)new_command_line16.str,
                                                     lpProcessAttributes, lpThreadAttributes,
                                                     bInheritHandles, dwCreationFlags,
                                                     lpEnvironment, lpCurrentDirectory,
                                                     lpStartupInfo, lpProcessInformation);


    Rich_Process process = {0};
    w32_rich_process_from_process_information(&process, lpProcessInformation);
    
    // update suspended process' image with our dll
    bool32 result2 = hk_update_process_with_dll(process, 0, tl_state->dll);

    // resume process execution if not already suspended
    if(!is_process_already_suspended)
    {
        DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    }

    scratch_end(scratch);
    return result1 && result2;
}

internal BOOL
tl_w32_hook__CreateProcessWithLogonW(LPCWSTR lpUsername, LPCWSTR lpDomain, LPCWSTR lpPassword, DWORD dwLogonFlags, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    Temp scratch = scratch_begin(0, 0);

    // append lpCommandLine with tide attributes
    String8  new_command_line8  = tl_append_command_line_with_tide_attributes(scratch.arena, str8_from_16(scratch.arena, str16_cstring(lpCommandLine)));
    String16 new_command_line16 = str16_from_8(scratch.arena, new_command_line8);

    // create suspended process
    bool32 is_process_already_suspended = dwCreationFlags & CREATE_SUSPENDED;
    dwCreationFlags |= CREATE_SUSPENDED;
    BOOL result1 = tl_w32_true__CreateProcessWithLogonW(lpUsername, lpDomain, lpPassword, dwLogonFlags,
                                                        lpApplicationName, (LPWSTR)new_command_line16.str,
                                                        dwCreationFlags, lpEnvironment, lpCurrentDirectory,
                                                        lpStartupInfo, lpProcessInformation);
    Rich_Process process = {0};
    w32_rich_process_from_process_information(&process, lpProcessInformation);

    // update suspended process' image with our dll
    bool32 result2 = hk_update_process_with_dll(process, 0, tl_state->dll);

    // resume process execution if not already suspended
    if(!is_process_already_suspended)
    {
        DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    }

    scratch_end(scratch);
    return result1 && result2;
}

internal BOOL
tl_w32_hook__CreateProcessWithTokenW(HANDLE hToken, DWORD dwLogonFlags, LPCWSTR lpApplicationName, LPWSTR lpCommandLine, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation)
{
    Temp scratch = scratch_begin(0, 0);

    // append lpCommandLine with tide attributes
    String8  new_command_line8  = tl_append_command_line_with_tide_attributes(scratch.arena, str8_from_16(scratch.arena, str16_cstring(lpCommandLine)));
    String16 new_command_line16 = str16_from_8(scratch.arena, new_command_line8);

    // create suspended process
    bool32 is_process_already_suspended = dwCreationFlags & CREATE_SUSPENDED;
    dwCreationFlags |= CREATE_SUSPENDED;
    BOOL result1 = tl_w32_true__CreateProcessWithTokenW(hToken, dwLogonFlags,
                                                        lpApplicationName, (LPWSTR)new_command_line16.str,
                                                        dwCreationFlags, lpEnvironment, lpCurrentDirectory,
                                                        lpStartupInfo, lpProcessInformation);
    
    Rich_Process process = {0};
    w32_rich_process_from_process_information(&process, lpProcessInformation);

    // update suspended process' image with our dll
    bool32 result2 = hk_update_process_with_dll(process, 0, tl_state->dll);

    // resume process execution if not already suspended
    if(!is_process_already_suspended)
    {
        DWORD prev_suspend_count = ResumeThread((HANDLE)process.main_thread.u64[0]);
    }

    scratch_end(scratch);
    return result1 && result2;
}

// Thread Creation

typedef struct TL_W32_Thread_Bundle TL_W32_Thread_Bundle;
struct TL_W32_Thread_Bundle
{
    LPTHREAD_START_ROUTINE original_start;
    LPVOID original_param;
};

internal DWORD WINAPI
tl_w32_proxy__start_routine(LPVOID lpParam)
{
    TL_W32_Thread_Bundle *bundle = (TL_W32_Thread_Bundle *)lpParam;

    LPTHREAD_START_ROUTINE target_func  = bundle->original_start;
    LPVOID                 target_param = bundle->original_param;
    VirtualFreeEx(GetCurrentProcess(), bundle, 0, MEM_RELEASE);

    if(tctx_selected() == 0)
    {
        TCTX *tctx = tctx_alloc();
        tctx_select(tctx);
    }

    return target_func(target_param);
}

internal HANDLE
tl_w32_hook__CreateThread(LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId)
{
    TL_W32_Thread_Bundle bundle = {0};
    LPVOID data_address = VirtualAllocEx(GetCurrentProcess(), 0, sizeof(bundle), MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
    if(!data_address)
    {
        // fallback
        return tl_w32_true__CreateThread(lpThreadAttributes, dwStackSize,
                                         lpStartAddress, lpParameter, // <-- original
                                         dwCreationFlags, lpThreadId);
    }

    bundle.original_start = lpStartAddress;
    bundle.original_param = lpParameter;
    WriteProcessMemory(GetCurrentProcess(), data_address, &bundle, sizeof(bundle), 0);

    return tl_w32_true__CreateThread(lpThreadAttributes, dwStackSize,
                                     tl_w32_proxy__start_routine, data_address, // <-- modified
                                     dwCreationFlags, lpThreadId);
}

internal HANDLE
tl_w32_hook__CreateRemoteThread(HANDLE hProcess, LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId)
{
    TL_W32_Thread_Bundle bundle = {0};
    LPVOID remote_data_address = VirtualAllocEx(hProcess, 0, sizeof(bundle), MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
    if(!remote_data_address)
    {
        // fallback
        return tl_w32_true__CreateRemoteThread(hProcess, lpThreadAttributes, dwStackSize,
                                               lpStartAddress, lpParameter, // <-- original
                                               dwCreationFlags, lpThreadId);
    }

    bundle.original_start = lpStartAddress;
    bundle.original_param = lpParameter;
    WriteProcessMemory(hProcess, remote_data_address, &bundle, sizeof(bundle), 0);

    return tl_w32_true__CreateRemoteThread(hProcess, lpThreadAttributes, dwStackSize,
                                           tl_w32_proxy__start_routine, remote_data_address, // <- modified
                                           dwCreationFlags, lpThreadId);
}

internal HANDLE
tl_w32_hook__CreateRemoteThreadEx(HANDLE hProcess, LPSECURITY_ATTRIBUTES lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPPROC_THREAD_ATTRIBUTE_LIST lpAttributeList, LPDWORD lpThreadId)
{
    TL_W32_Thread_Bundle bundle = {0};
    LPVOID remote_data_address = VirtualAllocEx(hProcess, 0, sizeof(bundle), MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
    if(!remote_data_address)
    {
        // fallback
        return tl_w32_true__CreateRemoteThreadEx(hProcess, lpThreadAttributes, dwStackSize,
                                                 lpStartAddress, lpParameter, // <-- original
                                                 dwCreationFlags, lpAttributeList, lpThreadId);
    }

    bundle.original_start = lpStartAddress;
    bundle.original_param = lpParameter;
    WriteProcessMemory(hProcess, remote_data_address, &bundle, sizeof(bundle), 0);

    return tl_w32_true__CreateRemoteThreadEx(hProcess, lpThreadAttributes, dwStackSize,
                                             tl_w32_proxy__start_routine, remote_data_address, // <-- modified
                                             dwCreationFlags, lpAttributeList, lpThreadId);
}

/////////////////////////
// Network Function Hooks

internal int
tl_w32_hook__send(SOCKET s, const char *buf, int len, int flags)
{
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0; // @TODO: Do something with this in measurement_engine.
    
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

    event.os = m_network_function_kind_os_table[event.network_function_kind]; // @Cleanup: this table can probably go and have os initialised in m_event_make();
    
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
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0; // @TODO
    
    event.socket.u64[0] = (u64)s;
    event.network_function_kind = tl_w32_network_function_kind_from_hook(s(this_function_name));
    event.protocol = tl_w32_protocol_from_socket(s);

    // extract endpoint information
    MemoryZeroStruct(&event.source_endpoint);
    event.target_endpoint = tl_w32_endpoint_from_sockaddr((SOCKADDR *)to);

    // store payload information
    String8 buffer = str8((u8 *)buf, len);
    //str8_list_push(scratch.arena, &event.payloads, buffer); // @broken: see above

    event.os = m_network_function_kind_os_table[event.network_function_kind];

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
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0; // @TODO
    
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

    event.os = m_network_function_kind_os_table[event.network_function_kind];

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
    Temp scratch = scratch_begin(0, 0);

    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0; // @TODO
    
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

    event.os = m_network_function_kind_os_table[event.network_function_kind];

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
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0; // @TODO
    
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

    event.os = m_network_function_kind_os_table[event.network_function_kind];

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
    Temp scratch = scratch_begin(0, 0);
    
    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0;
    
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

    event.os = m_network_function_kind_os_table[event.network_function_kind]; // @Cleanup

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
    Temp scratch = scratch_begin(0, 0);

    // grab event identifiers
    M_Event event = m_event_make();
    event.kind = 0;
    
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

    event.os = m_network_function_kind_os_table[event.network_function_kind]; // @Cleanup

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
    Temp scratch = scratch_begin(0, 0);

    // grab event indentifiers
    M_Event event = m_event_make();
    event.kind = 0;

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

    event.os = m_network_function_kind_os_table[event.network_function_kind]; // @Cleanup

    // call into core
    TL_HookKind hook_kind = tl_network_function_kind_hook_kind_table[event.network_function_kind];
    u64 result = tl_hook_kind_core_hook_table[hook_kind](&event);

    // return to program
    scratch_end(scratch);
    return result;
}

// dns

internal INT
tl_w32_hook__getaddrinfo(PCSTR pNodeName, PCSTR pServiceName, const ADDRINFOA *pHints, PADDRINFOA *ppResult)
{
    INT result = tl_w32_true__getaddrinfo(pNodeName, pServiceName, pHints, ppResult);
    //sh_message(0, s("TIDELIB"), s(this_function_name));
    return result;
}

internal INT
tl_w32_hook__GetAddrInfoW(PCWSTR pNodeName, PCWSTR pServiceName, const ADDRINFOW *pHints, PADDRINFOW *ppResult)
{
    INT result = tl_w32_true__GetAddrInfoW(pNodeName, pServiceName, pHints, ppResult);
    //sh_message(0, s("TIDELIB"), s(this_function_name));
    return result;
}

internal INT
tl_w32_hook__GetAddrInfoExA(PCSTR pName, PCSTR pServiceName, DWORD dwNameSpace, LPGUID lpNspId, const ADDRINFOEXA *hints, PADDRINFOEXA *ppResult, struct timeval *timeout, LPOVERLAPPED lpOverlapped, LPLOOKUPSERVICE_COMPLETION_ROUTINE lpCompletionRoutine, LPHANDLE lpNameHandle)
{
    INT result = tl_w32_true__GetAddrInfoExA(pName, pServiceName, dwNameSpace, lpNspId,
                                             hints, ppResult, timeout, lpOverlapped,
                                             lpCompletionRoutine, lpNameHandle);
    //sh_message(0, s("TIDELIB"), s(this_function_name));
    return result;
}

internal INT
tl_w32_hook__GetAddrInfoExW(PCWSTR pName, PCWSTR pServiceName, DWORD dwNameSpace, LPGUID lpNspId, const ADDRINFOEXW *hints, PADDRINFOEXW *ppResult, struct timeval *timeout, LPOVERLAPPED lpOverlapped, LPLOOKUPSERVICE_COMPLETION_ROUTINE lpCompletionRoutine, LPHANDLE lpNameHandle)
{
    INT result = tl_w32_true__GetAddrInfoExW(pName, pServiceName, dwNameSpace, lpNspId,
                                             hints, ppResult, timeout, lpOverlapped,
                                             lpCompletionRoutine, lpNameHandle);
    //sh_message(0, s("TIDELIB"), s(this_function_name));
    return result;
}
