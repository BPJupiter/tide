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

//~ fbt: our shared memory is in the form of a lock-free mpmc queue.
// we make good use of atomics to achieve this, meaning we care a great
// deal about cache line alignment for atomic ownership. (The cache line
// containing data manipulated by an atomic operation is fully owned
// by the execution thread manipulating it. We therefore align our metadata
// as well as each slot on a *minimum* alignment of a cache line.)
//
//   cache
//   line
//   __|__
//  /     \
// *-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
// | head  | tail  | count | slot1 |  ...  | slotN |
// *-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
// |       metadata        |       data slots      |
//
//

typedef struct TL_Queue_Slot TL_Queue_Slot;
struct AlignType(CACHE_LINE_SIZE) TL_Queue_Slot
{
    u64 turn;
    TL_Request_Bundle data;
};

typedef struct TL_Shared_Queue TL_Shared_Queue;
struct TL_Shared_Queue
{
    AlignType(CACHE_LINE_SIZE) u64 head;
    AlignType(CACHE_LINE_SIZE) u64 tail;
    AlignType(CACHE_LINE_SIZE) u64 slot_count;       // probably redundant AlignType
    AlignType(CACHE_LINE_SIZE) TL_Queue_Slot slots[];
};

////////////////////
// Globals

global TL_Shared_Queue *network_event_queue = 0;

////////////////////
// Shared Memory Queue Operations

internal void tl_enqueue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle);
internal void tl_dequeue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle);
internal bool32 tl_try_enqueue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle);
internal bool32 tl_try_dequeue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle);

////////////////////
// Top-Level Load Point

internal void tl_load_point(void);
internal void tl_unload_point(void);

#endif // TIDELIB_CORE_H
