// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

internal M_Event_Queue *
m_event_queue_alloc_(M_Event_Queue_Params *params)
{
    Temp scratch = scratch_begin(0, 0);
    M_Event_Queue *result = 0;

    String8 shared_memory_name = str8_cat(scratch.arena, params->memory_name_prefix, params->memory_name_identifier);

    Shared_Memory memory = shared_memory_alloc(params->memory_size, shared_memory_name);
    void *placeholder = reserve_memory_placeholders(params->memory_size*2, params->memory_size);
    void *base = shared_memory_view_replace_placeholder(memory, placeholder, r1u64(0, params->memory_size), AccessFlag_Read|AccessFlag_Write);
    void *base2 = shared_memory_view_replace_placeholder(memory, (void *)((u8 *)placeholder + params->memory_size), r1u64(0, params->memory_size), AccessFlag_Read|AccessFlag_Write);

    MemoryZero(base, params->memory_size);

    result = (M_Event_Queue *)base;
    result->slot_count = (params->memory_size - sizeof(M_Event_Queue))/sizeof(M_Event_Slot);

    scratch_end(scratch);
    return result;
}

internal void
m_event_queue_release(M_Event_Queue *queue)
{
    // @todo
}

internal M_Event_Queue *
m_event_queue_open_(M_Event_Queue_Params *params)
{
    Temp scratch = scratch_begin(0, 0);
    M_Event_Queue *result = 0;
    
    String8 shared_memory_name = str8_cat(scratch.arena, params->memory_name_prefix, params->memory_name_identifier);

    Shared_Memory memory = shared_memory_open(shared_memory_name);
    void *placeholder = reserve_memory_placeholders(params->memory_size*2, params->memory_size);
    void *base = shared_memory_view_replace_placeholder(memory, placeholder, r1u64(0, params->memory_size), AccessFlag_Read|AccessFlag_Write);
    void *base2 = shared_memory_view_replace_placeholder(memory, (void *)((u8 *)placeholder + params->memory_size), r1u64(0, params->memory_size), AccessFlag_Read|AccessFlag_Write);

    result = (M_Event_Queue *)base;

    scratch_end(scratch);
    return result;
}

internal void
m_event_queue_close(M_Event_Queue *queue)
{
    // @todo
}

internal void
m_event_enqueue(M_Event_Queue *queue, M_Event *event)
{
    u64 head = ins_atomic_u64_eval_inc(&queue->head);
    M_Event_Slot *slot = &queue->slots[head % queue->slot_count];
    for(; (head/queue->slot_count)*2 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy wait
    }
    MemoryCopyStruct(&slot->data, event);
    ins_atomic_u64_eval_assign(&slot->turn, ((head/queue->slot_count)*2) + 1);
}

internal void
m_event_dequeue(M_Event_Queue *queue, M_Event *event)
{
    u64 tail = ins_atomic_u64_eval_inc(&queue->tail);
    M_Event_Slot *slot = &queue->slots[tail % queue->slot_count];
    for(; ((tail/queue->slot_count)*2) + 1 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy wait
    }
    MemoryCopyStruct(event, &slot->data);
    ins_atomic_u64_eval_assign(&slot->turn, ((tail/queue->slot_count)*2) + 2);
}

internal bool32
m_event_try_enqueue(M_Event_Queue *queue, M_Event *event)
{
    u64 head = ins_atomic_u64_eval(&queue->head);
    for(;;)
    {
        M_Event_Slot *slot = &queue->slots[head % queue->slot_count];
        if((head/queue->slot_count)*2 == ins_atomic_u64_eval(&slot->turn))
        {
            if(head == ins_atomic_u64_eval_cond_assign(&queue->head, head+1, head))
            {
                MemoryCopyStruct(&slot->data, event);
                ins_atomic_u64_eval_assign(&slot->turn, ((head/queue->slot_count)*2) + 1);
                return 1;
            }
        }
        else
        {
            u64 prev_head = head;
            head = ins_atomic_u64_eval(&queue->head);
            if(head == prev_head)
            {
                return 0;
            }
        }
    }
}

internal bool32
m_event_try_dequeue(M_Event_Queue *queue, M_Event *event)
{
    u64 tail = ins_atomic_u64_eval(&queue->tail);
    for(;;)
    {
        M_Event_Slot *slot = &queue->slots[tail % queue->slot_count];
        if(((tail/queue->slot_count)*2) + 1 == ins_atomic_u64_eval(&slot->turn))
        {
            if(tail == ins_atomic_u64_eval_cond_assign(&queue->tail, tail+1, tail))
            {
                MemoryCopyStruct(event, &slot->data);
                ins_atomic_u64_eval_assign(&slot->turn, ((tail/queue->slot_count)*2) + 2);
                return 1;
            }
        }
        else
        {
            u64 prev_tail = tail;
            tail = ins_atomic_u64_eval(&queue->tail);
            if(tail == prev_tail)
            {
                return 0;
            }
        }
    }
}

