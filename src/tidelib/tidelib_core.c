// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

///////////////////
// Generated Code

#include "generated/tidelib.meta.c"

///////////////////
// Constants

#define TL_SHARED_MEMORY_SIZE Megabytes(1)
#define TL_SHARED_MEMORY_NAME_PREFIX "tidelib_memory"

////////////////////
// Shared Memory Queue Operations

internal void
tl_enqueue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle)
{
    u64 head = ins_atomic_u64_eval_inc(&queue->head);
    TL_Queue_Slot *slot = &queue->slots[head % queue->slot_count];
    for(; (head/queue->slot_count)*2 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy wait
    }
    MemoryCopyStruct(&slot->data, bundle);
    ins_atomic_u64_eval_assign(&slot->turn, ((head/queue->slot_count)*2) + 1);
}

internal void
tl_dequeue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle)
{
    u64 tail = ins_atomic_u64_eval_inc(&queue->tail);
    TL_Queue_Slot *slot = &queue->slots[tail % queue->slot_count];
    for(; ((tail/queue->slot_count)*2) + 1 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy wait
    }
    MemoryCopyStruct(bundle, &slot->data);
    ins_atomic_u64_eval_assign(&slot->turn, ((tail/queue->slot_count)*2) + 2);
}

internal bool32
tl_try_enqueue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle)
{
    u64 head = ins_atomic_u64_eval(&queue->head);
    for(;;)
    {
        TL_Queue_Slot *slot = &queue->slots[head % queue->slot_count];
        if((head/queue->slot_count)*2 == ins_atomic_u64_eval(&slot->turn))
        {
            if(head == ins_atomic_u64_eval_cond_assign(&queue->head, head+1, head))
            {
                MemoryCopyStruct(&slot->data, bundle);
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
tl_try_dequeue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle)
{
    u64 tail = ins_atomic_u64_eval(&queue->tail);
    for(;;)
    {
        TL_Queue_Slot *slot = &queue->slots[tail % queue->slot_count];
        if(((tail/queue->slot_count)*2) + 1 == ins_atomic_u64_eval(&slot->turn))
        {
            if(tail == ins_atomic_u64_eval_cond_assign(&queue->tail, tail+1, tail))
            {
                MemoryCopyStruct(bundle, &slot->data);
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


///////////////////
// On Load/Unload Points

internal void
tl_load_point(void)
{
    Temp scratch = scratch_begin(0, 0);
    
    // initialise hooking
    hk_lib_init();
    hk_lib_restore_import_table();

    // open shared memory initialised by parent
    String8 shared_memory_name = str8f(scratch.arena, TL_SHARED_MEMORY_NAME_PREFIX "_%I32u", get_process_info()->pid);
    Shared_Memory memory = shared_memory_open(shared_memory_name);
    void *placeholder = reserve_memory_placeholders(TL_SHARED_MEMORY_SIZE*2, TL_SHARED_MEMORY_SIZE);
    void *base = shared_memory_view_replace_placeholder(memory, placeholder, r1u64(0, TL_SHARED_MEMORY_SIZE), AccessFlag_Read|AccessFlag_Write);
    shared_memory_view_replace_placeholder(memory, (void *)((u8 *)placeholder + TL_SHARED_MEMORY_SIZE), r1u64(0, TL_SHARED_MEMORY_SIZE), AccessFlag_Read|AccessFlag_Write);

    network_event_queue = (TL_Shared_Queue *)base;
    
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

