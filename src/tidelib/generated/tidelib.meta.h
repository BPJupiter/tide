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

C_LINKAGE_BEGIN
extern TL_HookKind tl_network_function_kind_hook_kind_table[11];

C_LINKAGE_END

#endif // TIDELIB_META_H
