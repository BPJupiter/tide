// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

///////////////////
// Generated Code

#include "generated/tidelib.meta.c"

///////////////////
// On Load/Unload Points

internal void
tl_load_point(Cmd_Line *cmdline)
{
    Temp scratch = scratch_begin(0, 0);
    
    // initialise hooking
    hk_lib_init();
    hk_lib_restore_import_table();

    Arena *arena = arena_alloc();
    tl_state = push_array(arena, TL_State, 1);
    tl_state->arena = arena;

    tl_state->dll           = str8_copy(tl_state->arena, cmd_line_string(cmdline, s("tidelib_dll")));
    tl_state->c2u_memory_id = str8_copy(tl_state->arena, cmd_line_string(cmdline, s("tide_c2u_id")));
    tl_state->u2c_memory_id = str8_copy(tl_state->arena, cmd_line_string(cmdline, s("tide_u2c_id")));
    String8 c2u_identifier = str8_cat(scratch.arena, s("c2u_"), tl_state->c2u_memory_id);
    String8 u2c_identifier = str8_cat(scratch.arena, s("u2c_"), tl_state->u2c_memory_id);
    
    // open shared memory initialised by parent
    tl_state->c2u_queue = m_event_queue_open(.memory_name_identifier = c2u_identifier);
    //tl_state->u2c_queue = m_event_queue_open(.memory_name_identifier = u2c_identifier);

    
    // hook network functions
    hk_lib_transaction_begin();
    {
        hk_lib_register_all_threads_for_transaction();
#define X(truefunc, hookfunc) hk_lib_install_function(&(void *)truefunc, hookfunc);
        TL_FunctionHook_XList
#undef X
    }
    hk_lib_transaction_commit();

    scratch_end(scratch);
}

internal void
tl_unload_point(void)
{
    
}

