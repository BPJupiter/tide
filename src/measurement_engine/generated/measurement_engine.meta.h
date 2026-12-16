// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

#ifndef MEASUREMENT_ENGINE_META_H
#define MEASUREMENT_ENGINE_META_H

typedef enum M_NetworkFunctionKind
{
M_NetworkFunctionKind_Null,
M_NetworkFunctionKind_Win32send,
M_NetworkFunctionKind_Win32sendto,
M_NetworkFunctionKind_Win32WSASend,
M_NetworkFunctionKind_Win32WSASendTo,
M_NetworkFunctionKind_Win32recv,
M_NetworkFunctionKind_Win32recvfrom,
M_NetworkFunctionKind_Win32WSARecv,
M_NetworkFunctionKind_Win32WSARecvFrom,
M_NetworkFunctionKind_Win32getaddrinfo,
M_NetworkFunctionKind_Win32GetAddrInfoW,
M_NetworkFunctionKind_Win32GetAddrInfoExA,
M_NetworkFunctionKind_Win32GetAddrInfoExW,
M_NetworkFunctionKind_Linuxsend,
M_NetworkFunctionKind_Linuxrecv,
M_NetworkFunctionKind_COUNT,
} M_NetworkFunctionKind;

internal String8 m_string_from_network_function_kind(M_NetworkFunctionKind v);
C_LINKAGE_BEGIN
extern OperatingSystem m_network_function_kind_os_table[15];

C_LINKAGE_END

#endif // MEASUREMENT_ENGINE_META_H
