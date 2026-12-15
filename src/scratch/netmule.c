// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

////////////////////
// Build Options

#define BUILD_TITLE "NETMULE"
#define BUILD_CONSOLE_INTERFACE 1

//////////////
// Includes

#include "base/base_inc.h"
#include "shell/shell_inc.h"
#include "net/net_inc.h"
#include "dns/dns_inc.h"

#include "base/base_inc.c"
#include "shell/shell_inc.c"
#include "net/net_inc.c"
#include "dns/dns_inc.c"

///////////////
// OS Check

#if !OS_WINDOWS
# error This program only tests win32 network functions.
#endif


internal void
bsd_tcp(void)
{
    // tests the bsd functions:
    // - socket
    // - setsockopt
    // - connect
    // - send
    // - recv
    // - closesocket
    Temp scratch = scratch_begin(0, 0);
    
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    DWORD timeout = 5000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(53);
    inet_pton(AF_INET, "8.8.8.8", &server_addr.sin_addr);

    if(connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
    {
        printf("connect failed: %d\n", WSAGetLastError());
        goto end;
    }
    printf("connected to 8.8.8.8:53\n");

    DNS_Msg msg = dns_msg_make(scratch.arena, s("www.example.org"), DNS_Type_A);
    String8 query = dns_pack_msg(scratch.arena, msg, 1);

    int bytes_sent = send(sock, (const char *)query.str, query.size, 0);
    if(bytes_sent == SOCKET_ERROR)
    {
        printf("send failed: %d\n", WSAGetLastError());
        goto end;
    }
    printf("sent %d bytes.\n", bytes_sent);

    u8 recv_buf[512] = {0};
    int bytes_recvd = recv(sock, (char *)recv_buf, sizeof(recv_buf), 0);
    if(bytes_recvd > 0)
    {
        DNS_Msg response = dns_unpack_msg(scratch.arena, str8(recv_buf, bytes_recvd), 1);
        String8 header_string = dns_string_from_msg_header(scratch.arena, response.header);
        
        printf("recvd %d bytes:\n", bytes_recvd);
        printf("%.*s\n", str8_varg(header_string));
        String8_List answers = dns_strings_from_msg_answers(scratch.arena, &response);
        for(String8_Node *n = answers.first; n != 0; n = n->next)
        {
            // @Todo: figure out why TCP names aren't coming through properly
            // .... name decompression bug?
            printf("%.*s\n", str8_varg(n->string));
        }
    }
    else if(bytes_recvd == 0)
    {
        printf("connection closed by server.\n");
    }
    else
    {
        printf("recv failed: %d\n", WSAGetLastError());
    }

 end:;
    scratch_end(scratch);
    closesocket(sock);
}

internal void
bsd_udp(void)
{
    // tests the bsd functions:
    // - socket
    // - setsockopt
    // - sendto
    // - recvfrom
    // - closesocket
    Temp scratch = scratch_begin(0, 0);
    
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if(sock == INVALID_SOCKET)
    {
        printf("socket failed: %d\n", WSAGetLastError());
        goto end;
    }

    DWORD timeout = 5000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(53);
    inet_pton(AF_INET, "8.8.8.8", &server_addr.sin_addr);

    DNS_Msg msg = dns_msg_make(scratch.arena, s("www.example.org"), DNS_Type_A);
    String8 query = dns_pack_msg(scratch.arena, msg, 0);

    int addrlen = sizeof(server_addr);
    int bytes_sent = sendto(sock, (const char *)query.str, query.size, 0, (struct sockaddr *)&server_addr, addrlen);
    if(bytes_sent == SOCKET_ERROR)
    {
        printf("sendto failed: %d\n", WSAGetLastError());
        goto end;
    }
    printf("sent %d bytes.\n", bytes_sent);

    u8 recv_buf[512];
    int bytes_recvd = recvfrom(sock, (char *)recv_buf, sizeof(recv_buf), 0, (struct sockaddr *)&server_addr, &addrlen);
    if(bytes_recvd > 0)
    {
        DNS_Msg response = dns_unpack_msg(scratch.arena, str8(recv_buf, bytes_recvd), 0);
        String8 header_string = dns_string_from_msg_header(scratch.arena, response.header);
        
        printf("recvd %d bytes:\n", bytes_recvd);
        printf("%.*s\n", str8_varg(header_string));
        String8_List answers = dns_strings_from_msg_answers(scratch.arena, &response);
        for(String8_Node *n = answers.first; n != 0; n = n->next)
        {
            printf("%.*s\n", str8_varg(n->string));
        }
    }
    else if(bytes_recvd == 0)
    {
        printf("connection closed by server.\n");
    }
    else
    {
        printf("recvfrom failed: %d\n", WSAGetLastError());
    }

 end:;
    scratch_end(scratch);
    closesocket(sock);
}

internal void
wsa_tcp(void)
{
    // tests the wsa functions:
    // - WSASocket
    // - setsockopt
    // - WSAConnect
    // - WSASend
    // - WSARecv
    // - closesocket
    Temp scratch = scratch_begin(0, 0);

    SOCKET sock = WSASocketA(AF_INET, SOCK_STREAM, IPPROTO_TCP, 0, 0, 0);

    DWORD timeout = 5000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));

    SOCKADDR_IN server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(53);
    inet_pton(AF_INET, "8.8.8.8", &server_addr.sin_addr);

    if(WSAConnect(sock, (SOCKADDR *)&server_addr, sizeof(server_addr), 0, 0, 0, 0) == SOCKET_ERROR)
    {
        printf("WSAConnect failed: %d\n", WSAGetLastError());
        goto end;
    }
    printf("connected to 8.8.8.8\n");

    DNS_Msg msg = dns_msg_make(scratch.arena, s("www.example.org"), DNS_Type_A);
    String8 query = dns_pack_msg(scratch.arena, msg, 1);

    WSABUF wsasend_buf = {0};
    wsasend_buf.len = query.size;
    wsasend_buf.buf = query.str;
    DWORD bytes_sent = 0;
    if(WSASend(sock, &wsasend_buf, 1, &bytes_sent, 0, 0, 0) == SOCKET_ERROR)
    {
        printf("WSASend failed: %d\n", WSAGetLastError());
        goto end;
    }
    printf("sent %d bytes.\n", bytes_sent);

    u8 recv_buf[512] = {0};
    WSABUF wsarecv_buf = {0};
    wsarecv_buf.len = sizeof(recv_buf);
    wsarecv_buf.buf = recv_buf;
    DWORD bytes_recvd = 0;
    DWORD flags = 0;
    if(WSARecv(sock, &wsarecv_buf, 1, &bytes_recvd, &flags, 0, 0) == SOCKET_ERROR)
    {
        printf("WSARecv failed: %d\n", WSAGetLastError());
        goto end;
    }
    if(bytes_recvd > 0)
    {
        DNS_Msg response = dns_unpack_msg(scratch.arena, str8(recv_buf, bytes_recvd), 1);
        String8 header_string = dns_string_from_msg_header(scratch.arena, response.header);

        printf("recvd %d bytes:\n", bytes_recvd);
        printf("%.*s\n", str8_varg(header_string));
        String8_List answers = dns_strings_from_msg_answers(scratch.arena, &response);
        for(String8_Node *n = answers.first; n != 0; n = n->next)
        {
            printf("%.*s\n", str8_varg(n->string));
        }
    }
    else if(bytes_recvd == 0)
    {
        printf("connection closed by server.\n");
    }

 end:;
    closesocket(sock);
    scratch_end(scratch);
}

internal void
wsa_udp(void)
{
    // tests the wsa functions:
    // - WSASocket
    // - setsockopt
    // - WSASendTo
    // - WSARecvFrom
    // - closesocket
    Temp scratch = scratch_begin(0, 0);

    SOCKET sock = WSASocket(AF_INET, SOCK_DGRAM, IPPROTO_UDP, 0, 0, 0);

    DWORD timeout = 5000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));

    SOCKADDR_IN server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(53);
    inet_pton(AF_INET, "8.8.8.8", &server_addr.sin_addr);

    DNS_Msg msg = dns_msg_make(scratch.arena, s("www.example.org"), DNS_Type_A);
    String8 query = dns_pack_msg(scratch.arena, msg, 0);
    WSABUF wsasendto_buf = {0};
    wsasendto_buf.len = query.size;
    wsasendto_buf.buf = query.str;
    int addrlen = sizeof(server_addr);
    DWORD bytes_sent = 0;
    if(WSASendTo(sock, &wsasendto_buf, 1, &bytes_sent, 0, (SOCKADDR *)&server_addr, sizeof(server_addr), 0, 0) == SOCKET_ERROR)
    {
        printf("WSASendTo failed: %d\n", WSAGetLastError());
        goto end;
    }
    printf("sent %d bytes.\n", bytes_sent);

    u8 recv_buf[512];
    WSABUF wsarecvfrom_buf = {0};
    wsarecvfrom_buf.len = sizeof(recv_buf);
    wsarecvfrom_buf.buf = recv_buf;
    DWORD bytes_recvd = 0;
    DWORD flags = 0;
    if(WSARecvFrom(sock, &wsarecvfrom_buf, 1, &bytes_recvd, &flags, (SOCKADDR *)&server_addr, &addrlen, 0, 0) == SOCKET_ERROR)
    {
        printf("WSARecvFrom failed: %d\n", WSAGetLastError());
        goto end;
    }
    if(bytes_recvd > 0)
    {
        DNS_Msg response = dns_unpack_msg(scratch.arena, str8(recv_buf, bytes_recvd), 0);
        String8 header_string = dns_string_from_msg_header(scratch.arena, response.header);

        printf("recvd %d bytes:\n", bytes_recvd);
        printf("%.*s\n", str8_varg(header_string));
        String8_List answers = dns_strings_from_msg_answers(scratch.arena, &response);
        for(String8_Node *n = answers.first; n != 0; n = n->next)
        {
            printf("%.*s\n", str8_varg(n->string));
        }
    }
    else if(bytes_recvd == 0)
    {
        printf("connection closed by server.\n");
    }

 end:;
    closesocket(sock);
    scratch_end(scratch);
}

internal void
dns_request_tick(void *params)
{
    for(u64 it = 0; it < 10; it += 1)
    {
        bsd_udp();
        sleep_ms(1000);
    }
}

internal void
entry_point(Cmd_Line *cmdline)
{
    Temp scratch = scratch_begin(0, 0);

#if 0
    printf("PROC_THREAD_ATTRIBUTE_GROUP_AFFINITY:        %I32x\n"
           "PROC_THREAD_ATTRIBUTE_HANDLE_LIST:           %I32x\n"
           "PROC_THREAD_ATTRIBUTE_IDEAL_PROCESSOR:       %I32x\n"
           "PROC_THREAD_ATTRIBUTE_MACHINE_TYPE:          %I32x\n"
           "PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY:     %I32x\n"
           "PROC_THREAD_ATTRIBUTE_PARENT_PROCESS:        %I32x\n"
           "PROC_THREAD_ATTRIBUTE_PREFERRED_NODE:        %I32x\n"
           "PROC_THREAD_ATTRIBUTE_UMS_THREAD:            %I32x\n"
           "PROC_THREAD_ATTRIBUTE_SEUCRITY_CAPABILITIES: %I32x\n"
           "PROC_THREAD_ATTRIBUTE_PROTECTION_LEVEL:      %I32x\n"
           "PROC_THREAD_ATTRIBUTE_CHILD_PROCESS_POLICY:  %I32x\n"
           "PROC_THREAD_ATTRIBUTE_DESKTOP_APP_POLICY:    %I32x\n"
           "PROC_THREAD_ATTRIBUTE_JOB_LIST:              %I32x\n"
           "PROC_THREAD_ATTRIBUTE_ENABLE_OPTIONAL_XSTATE_FEATURES: %I32x\n",
           PROC_THREAD_ATTRIBUTE_GROUP_AFFINITY,
           PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
           PROC_THREAD_ATTRIBUTE_IDEAL_PROCESSOR,
           PROC_THREAD_ATTRIBUTE_MACHINE_TYPE,
           PROC_THREAD_ATTRIBUTE_MITIGATION_POLICY,
           PROC_THREAD_ATTRIBUTE_PARENT_PROCESS,
           PROC_THREAD_ATTRIBUTE_PREFERRED_NODE,
           PROC_THREAD_ATTRIBUTE_UMS_THREAD,
           PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES,
           PROC_THREAD_ATTRIBUTE_PROTECTION_LEVEL,
           PROC_THREAD_ATTRIBUTE_CHILD_PROCESS_POLICY,
           PROC_THREAD_ATTRIBUTE_DESKTOP_APP_POLICY,
           PROC_THREAD_ATTRIBUTE_JOB_LIST,
           PROC_THREAD_ATTRIBUTE_ENABLE_OPTIONAL_XSTATE_FEATURES);
#endif

    if(!cmd_line_has_flag(cmdline, s("no_child")))
    {
        launch_cmd_line(str8f(scratch.arena, "%S --no_child", get_process_info()->binary_file_path));
    }
    
    // bsd API functions
    printf("--- BSD API ---------\n");
    printf(" -- IPv4 --\n");
    printf("  - TCP -\n");
    bsd_tcp();
    printf("  - UDP -\n");
    bsd_udp();

    // wsa API functions
    printf("--- WSA API ---------\n");
    printf(" -- IPv4 --\n");
    printf("  - TCP -\n");
    wsa_tcp();
    printf("  - UDP -\n");
    wsa_udp();

    wsa_tcp();
    wsa_udp();

    // launch dns threads
    printf("--- Launching DNS tick threads ---------\n");
    Thread *async_threads = 0;
    u64 lane_broadcast_val = 0;
    {
        u64 num_main_threads = 1;
        u64 num_async_threads = get_system_info()->logical_processor_count;
        u64 num_main_threads_clamped = Min(num_async_threads, num_main_threads);
        num_async_threads -= num_main_threads_clamped;
        String8 num_async_threads_string = cmd_line_string(cmdline, str8_lit("netmule_thread_count"));
        if(num_async_threads_string.size != 0)
        {
            try_u64_from_str8_c_rules(num_async_threads_string, &num_async_threads);
        }
        num_async_threads = Max(1, num_async_threads);
        Barrier barrier = barrier_alloc(num_async_threads);
        Lane_Ctx *lane_ctxs = push_array(scratch.arena, Lane_Ctx, num_async_threads);
        async_threads_count = num_async_threads;
        async_threads = push_array(scratch.arena, Thread, async_threads_count);
        for EachIndex(idx, num_async_threads)
        {
            lane_ctxs[idx].lane_idx = idx;
            lane_ctxs[idx].lane_count = async_threads_count;
            lane_ctxs[idx].barrier = barrier;
            lane_ctxs[idx].broadcast_memory = &lane_broadcast_val;
            async_threads[idx] = thread_launch(dns_request_tick, &lane_ctxs[idx]);
        }

        for EachIndex(idx, num_async_threads)
        {
            thread_join(async_threads[idx], max_u64);
        }
    }

    scratch_end(scratch);
}
