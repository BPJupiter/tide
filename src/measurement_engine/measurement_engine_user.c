// Copyright (C) Frances Barnard Telfar. All Rights Reserved.

/////////////////////
// Event Construction Helpers

internal M_Event
m_event_make(void)
{
    M_Event event = {0};
    event.timestamp = now_time_us();
    event.pid = get_process_info()->pid;
    event.tid = tid();
    return event;
}

internal M_Event_Array
m_event_array_from_list(Arena *arena, M_Event_List events)
{
    M_Event_Array array = {0};
    array.count = events.count;
    array.v = push_array(arena, M_Event, array.count);
    u64 it = 0;
    for(M_Event_Node *n = events.first; n != 0; n = n->next, it += 1)
    {
        array.v[it] = n->v;
    }
    return array;
}
