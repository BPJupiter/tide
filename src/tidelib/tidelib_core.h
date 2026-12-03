// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef TIDELIB_CORE_H
#define TIDELIB_CORE_H

/////////////////////
// Generated Code

#include "generated/tidelib.meta.h"

///////////////////////
// Information Bundles

typedef struct TL_Request_Bundle TL_Request_Bundle;
struct TL_Request_Bundle
{
    // @Todo: pre vs. post-processing identifier.
    u64 socket;
    TL_NetworkFunctionKind network_function_kind;
    NET_Protocol protocol;
    NET_Endpoint source_endpoint;
    NET_Endpoint target_endpoint;
    String8_List payloads;
};

////////////////////
// Core Hook Types

#define TL_CORE_HOOK_FUNCTION_SIG(name) u64 name(TL_Request_Bundle *bundle)
#define TL_CORE_HOOK_FUNCTION_NAME(name) ti_core_hook__##name
#define TL_CORE_HOOK_FUNCTION_DEF(name) internal TL_CORE_HOOK_FUNCTION_SIG(TL_CORE_HOOK_FUNCTION_NAME(name))
typedef TL_CORE_HOOK_FUNCTION_SIG(TL_Core_Hook_Function_Type);

////////////////////
// Shared Ring Buffer

typedef struct TL_Shared_Ring TL_Shared_Ring;
struct TL_Shared_Ring
{
    Ring ring;
    CondVar condvar;
};

////////////////////
// Top-Level Load Point

internal void tl_load_point(void);
internal void tl_unload_point(void);

#endif // TIDELIB_CORE_H
