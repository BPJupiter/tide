// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "generated/tidelib_hooks.meta.c"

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

