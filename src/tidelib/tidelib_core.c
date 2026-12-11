// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

///////////////////
// Generated Code

#include "generated/tidelib.meta.c"

///////////////////
// On Load/Unload Points

internal void
tl_load_point(void)
{
    Temp scratch = scratch_begin(0, 0);
    
    // initialise hooking
    hk_lib_init();
    hk_lib_restore_import_table();

    Arena *arena = arena_alloc();
    tl_state = push_array(arena, TL_State, 1);
    tl_state->arena = arena;

    // open shared memory initialised by parent
    String8 identifier = str8f(scratch.arena, "%I32u", get_process_info()->pid); // @Cleanup it's probably better to read off of the command line here. The spawning injector process may want to use its own identifier at some point, rather than just the PID of the spawned process.
    tl_state->c2u_queue = m_event_queue_open(.memory_name_identifier = identifier);
    
    // hook network functions
    hk_lib_transaction_begin();
    {
        hk_lib_register_all_threads_for_transaction();
#define X(truefunc, hookfunc) hk_lib_install_function(&(void *)truefunc, hookfunc);
        TL_NetworkFunctionHook_XList
#undef X
    }
    hk_lib_transaction_commit();

    scratch_end(scratch);
}

internal void
tl_unload_point(void)
{
    
}

