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
TL_NetworkFunctionKind_Win32recv,
TL_NetworkFunctionKind_Linuxsend,
TL_NetworkFunctionKind_Linuxrecv,
TL_NetworkFunctionKind_COUNT,
} TL_NetworkFunctionKind;

typedef void TL_Null_Type(void);
typedef void TL_Send_Type(void);
typedef void TL_Recv_Type(void);
typedef struct TL_Hook_Sig TL_Hook_Sig;
struct TL_Hook_Sig
{
TL_HookKind kind;
union
{
TL_Null_Type *null;
TL_Send_Type *send;
TL_Recv_Type *recv;
} sig;
};
C_LINKAGE_BEGIN
extern OperatingSystem tl_network_function_kind_os_table[5];
extern TL_HookKind tl_network_function_kind_hook_kind_table[5];

C_LINKAGE_END

#endif // TIDELIB_META_H
