// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "generated/tidelib_hooks.meta.c"

//////////////////////
// Platform Layer Helpers

internal String8
tl_append_command_line_with_tide_attributes(Arena *arena, String8 command_line)
{
    Temp scratch = scratch_begin(&arena, 1);
    
    String8_List command_list = {0};
    str8_list_push(scratch.arena, &command_list, command_line);
    str8_list_push(scratch.arena, &command_list, str8_cat(scratch.arena, s("--tidelib_dll="), tl_state->dll));
    str8_list_push(scratch.arena, &command_list, str8_cat(scratch.arena, s("--tide_c2u_id="), tl_state->c2u_memory_id));
    str8_list_push(scratch.arena, &command_list, str8_cat(scratch.arena, s("--tide_u2c_id="), tl_state->u2c_memory_id));
    String8 new_command_line = str8_list_join(arena, &command_list, &(String_Join){.sep = s(" ")});
    
    scratch_end(scratch);
    return new_command_line;
}


//////////////////////////
// Core Hook Function Logic

TL_CORE_HOOK_FUNCTION_DEF(null)
{
    return 0;
}

TL_CORE_HOOK_FUNCTION_DEF(send)
{
    Temp scratch = scratch_begin(0, 0);
    
    u64 result = 0;
    m_event_enqueue(tl_state->c2u_queue, event);
    
    scratch_end(scratch);
    return result;
}

TL_CORE_HOOK_FUNCTION_DEF(recv)
{
    Temp scratch = scratch_begin(0, 0);

    u64 result = 0;
    m_event_enqueue(tl_state->c2u_queue, event);

    scratch_end(scratch);
    return result;
}

