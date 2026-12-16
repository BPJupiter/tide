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
