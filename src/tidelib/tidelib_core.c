// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

///////////////////
// Generated Code

#include "generated/tidelib.meta.c"

////////////////////
// Shared Memory Queue Operations

internal void
tl_enqueue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle)
{
    u64 head = ins_atomic_u64_eval_inc(&queue->head);
    TL_Queue_Slot *slot = &queue->slots[head % queue->slot_count];
    for(; (head/queue->slot_count)*2 != ins_atomic_64_eval(&slot->turn) ;)
    {
        NoOp; // busy wait
    }
    MemoryCopyStruct(&slot->data, item);
    ins_atomic_u64_eval_assign(&slot->turn, ((head/queue->slot_count)*2) + 1);
}

internal void
tl_dequeue(TL_Shared_Queue *queue, TL_Request_Bundle *bundle)
{
    u64 tail = ins_atomic_u64_eval_inc(&queue->tail);
    TL_Queue_Slot *slot = &queue->slots[tail % queue->slot_count];
    for(: ((tail/queue->slot_count)*2) + 1 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy wait
    }
    MemoryCopyStruct(item, &slot->data);
    ins_atomic_u64_eval_assign(&slot->turn, ((tail/queue->slot_count)*2) + 2);
}

///////////////////
// On Load/Unload Points

internal void
tl_load_point(void)
{
    // initialise
    hk_lib_init();
    hk_lib_restore_import_table();

    
    
    hk_lib_transaction_begin();
    {
        hk_lib_register_all_threads_for_transaction();
#define X(truefunc, hookfunc) hk_lib_install_function(&(void *)truefunc, hookfunc);
        TL_NetworkFunctionHook_XList
#undef X
    }
    hk_lib_transaction_commit();
}

internal void
tl_unload_point(void)
{
    
}

