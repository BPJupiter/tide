// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

#ifndef TIDELIB_META_H
#define TIDELIB_META_H

typedef enum TL_HookKind
{
TL_HookKind_Null,
TL_HookKind_Send,
TL_HookKind_Recv,
TL_HookKind_COUNT,
} TL_HookKind;

typedef enum TL_NetworkFunctionKind
{
TL_NetworkFunctionKind_Null,
TL_NetworkFunctionKind_Win32send,
TL_NetworkFunctionKind_Win32sendto,
TL_NetworkFunctionKind_Win32WSASend,
TL_NetworkFunctionKind_Win32WSASendTo,
TL_NetworkFunctionKind_Win32recv,
TL_NetworkFunctionKind_Win32recvfrom,
TL_NetworkFunctionKind_Win32WSARecv,
TL_NetworkFunctionKind_Win32WSARecvFrom,
TL_NetworkFunctionKind_Linuxsend,
TL_NetworkFunctionKind_Linuxrecv,
TL_NetworkFunctionKind_COUNT,
} TL_NetworkFunctionKind;

internal String8 tl_string_from_network_function_kind(TL_NetworkFunctionKind v);
C_LINKAGE_BEGIN
extern OperatingSystem tl_network_function_kind_os_table[11];
extern TL_HookKind tl_network_function_kind_hook_kind_table[11];

C_LINKAGE_END

#endif // TIDELIB_META_H
