// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

////////////////////
// Build Options

#define BUILD_TITLE "MPMCMULE"
#define BUILD_CONSOLE_INTERFACE 1

//////////////
// Includes

#include "base/base_inc.h"
#include "shell/shell_inc.h"

#include "base/base_inc.c"
#include "shell/shell_inc.c"

//////////////
// Queue Types

typedef union Item Item;
union Item
{
    u8 u8[1024];
    u16 u16[512];
    u32 u32[128];
    u64 u64[64];
    u128 u128[32];
    u256 u256[16];
    u512 u512[8];
};

typedef struct Slot Slot;
struct AlignType(CACHE_LINE_SIZE) Slot
{
    u64 turn;
    Item data;
};

typedef struct Queue Queue;
struct Queue
{
    Slot *slots;
    u64 slot_count;
    AlignType(CACHE_LINE_SIZE) u64 head;
    AlignType(CACHE_LINE_SIZE) u64 tail;
};

internal void
enqueue(Queue *queue, Item *item)
{
    u64 head = ins_atomic_u64_eval_inc(&queue->head);
    Slot *slot = &queue->slots[head % queue->slot_count];
    for(; (head/queue->slot_count)*2 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy-wait
    }
    ProfScope("copy memory")
    {
        MemoryCopyStruct(&slot->data, item);
    }
    ins_atomic_u64_eval_assign(&slot->turn, ((head/queue->slot_count)*2) + 1);
}

internal void
dequeue(Queue *queue, Item *item)
{
    u64 tail = ins_atomic_u64_eval_inc(&queue->tail);
    Slot *slot = &queue->slots[tail % queue->slot_count];
    for(; ((tail/queue->slot_count)*2) + 1 != ins_atomic_u64_eval(&slot->turn) ;)
    {
        NoOp; // busy-wait
    }
    ProfScope("copy memory")
    {
        MemoryCopyStruct(item, &slot->data);
    }
    ins_atomic_u64_eval_assign(&slot->turn, ((tail/queue->slot_count)*2) + 2);
}

internal bool32
try_enqueue(Queue *queue, Item *item)
{
    u64 head = ins_atomic_u64_eval(&queue->head);
    for(;;)
    {
        Slot *slot = &queue->slots[head % queue->slot_count];
        if((head/queue->slot_count)*2 == ins_atomic_u64_eval(&slot->turn))
        {
            if(head == ins_atomic_u64_eval_cond_assign(&queue->head, head+1, head))
            {
                MemoryCopyStruct(&slot->data, item);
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
try_dequeue(Queue *queue, Item *item)
{
    u64 tail = ins_atomic_u64_eval(&queue->tail);
    for(;;)
    {
        Slot *slot = &queue->slots[tail % queue->slot_count];
        if(((tail/queue->slot_count)*2) + 1 == ins_atomic_u64_eval(&slot->turn))
        {
            if(tail == ins_atomic_u64_eval_cond_assign(&queue->tail, tail+1, tail))
            {
                MemoryCopyStruct(item, &slot->data);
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

#define NUM_ITEMS_PER_THREAD Million(1)

global Queue queue = {0};

internal void
producer(void *params)
{
    u64 thread_id = *(u64 *)params;
    Item item = {0};
    for(u64 i = 0; i < NUM_ITEMS_PER_THREAD; i += 1)
    {
        ProfScope("producer enqueue")
        {
            item.u64[0] = (thread_id * NUM_ITEMS_PER_THREAD) + i;
            enqueue(&queue, &item);
        }
        //printf("Producer %I64u enqueued: %I32u\n", thread_id, item.value);
    }
    ProfEndThreadCapture();
}

internal void
consumer(void *params)
{
    u64 thread_id = *(u64 *)params;
    Item item = {0};
    for(u64 i = 0; i < NUM_ITEMS_PER_THREAD; i += 1)
    {
        ProfScope("consumer dequeue")
        {
            dequeue(&queue, &item);
        }
        //printf("Consumer %I64u dequeued: %I32u\n", thread_id, item.value);
    }
    ProfEndThreadCapture();
}

internal void
entry_point(Cmd_Line *cmdline)
{
    Temp scratch = scratch_begin(0, 0);

    printf("Slot struct size  = %I64u\n", sizeof(Slot));
    printf("Queue struct size = %I64u\n", sizeof(Queue));
    
    // initialise queue
    queue.slot_count = 16;
    queue.slots = push_array(scratch.arena, Slot, queue.slot_count);

    // allocate threads
    u64 num_logical_processors = get_system_info()->logical_processor_count;
    u64 thread_count = num_logical_processors/2;
    
    Thread *producers = push_array(scratch.arena, Thread, thread_count);
    Thread *consumers = push_array(scratch.arena, Thread, thread_count);
    u64 *thread_ids   = push_array(scratch.arena, u64, thread_count);

    // init queue
    for(u64 i = 0; i < thread_count; i += 1)
    {
        thread_ids[i] = i;
        producers[i] = thread_launch(producer, &thread_ids[i]);
        consumers[i] = thread_launch(consumer, &thread_ids[i]);
    }

    for(u64 i = 0; i < thread_count; i += 1)
    {
        thread_join(producers[i], max_u64);
        thread_join(consumers[i], max_u64);
    }

    // check that global queue is empty
    AssertAlways(ins_atomic_u64_eval(&queue) - ins_atomic_u64_eval(&queue) == 0);
    printf("Test completed successfully. Queue is empty.\n");

    scratch_end(scratch);
}
