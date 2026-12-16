// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef TIDELIB_CORE_H
#define TIDELIB_CORE_H

/////////////////////
// Generated Code

#include "generated/tidelib.meta.h"

////////////////////
// Core Hook Types

#define TL_CORE_HOOK_FUNCTION_SIG(name) u64 name(M_Event *event)
#define TL_CORE_HOOK_FUNCTION_NAME(name) ti_core_hook__##name
#define TL_CORE_HOOK_FUNCTION_DEF(name) internal TL_CORE_HOOK_FUNCTION_SIG(TL_CORE_HOOK_FUNCTION_NAME(name))
typedef TL_CORE_HOOK_FUNCTION_SIG(TL_Core_Hook_Function_Type);

//////////////////////
// Main Library State

typedef struct TL_State TL_State;
struct TL_State
{
    // basic
    Arena *arena;

    // dll
    String8 dll;

    // ctrl -> user event ring buffer
    String8 c2u_memory_id;
    M_Event_Queue *c2u_queue;

    // user -> ctrl event ring buffer
    String8 u2c_memory_id;
    M_Event_Queue *u2c_queue;
};

//////////////////////
// Globals

global TL_State *tl_state = 0;

////////////////////
// Top-Level Load Point

internal void tl_load_point(Cmd_Line *cmdline);
internal void tl_unload_point(void);

#endif // TIDELIB_CORE_H
