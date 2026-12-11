// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef MEASUREMENT_ENGINE_CTRL_H
#define MEASUREMENT_ENGINE_CTRL_H

//////////////////////
// Shared Ring Buffer
//
//~ fbt: our shared memory is in the form of a lock-free mpmc queue.
// we make good use of atomics to achieve this, meaning we care a great
// deal about cache line alignment for atomic ownership. (The cache line
// containing data manipulated by an atomic operation is fully owned
// by the execution thread manipulating it. We therefore align our metadata
// as well as each slot on a *minimum* alignment of a cache line.)
//
//   cache
//   line
//   __|__
//  /     \
// *-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
// | head  | tail  | count | slot1 |  ...  | slotN |
// *-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*
// |       metadata        |       data slots      |
//
//

typedef struct M_Event_Slot M_Event_Slot;
struct AlignType(CACHE_LINE_SIZE) M_Event_Slot
{
    u64 turn;
    M_Event data;
};

typedef struct M_Event_Queue_Params M_Event_Queue_Params;
struct M_Event_Queue_Params
{
    u64 memory_size;
    String8 memory_name_prefix;
    String8 memory_name_identifier;
};

typedef struct M_Event_Queue M_Event_Queue;
struct M_Event_Queue
{
    AlignType(CACHE_LINE_SIZE) u64 head;
    AlignType(CACHE_LINE_SIZE) u64 tail;
    AlignType(CACHE_LINE_SIZE) u64 slot_count;       // probably redundant AlignType
    AlignType(CACHE_LINE_SIZE) M_Event_Slot slots[];
};

/////////////////////
// Event Queue Operations

global u64 m_event_queue_default_size = Megabytes(4);
global String8 m_event_queue_default_name_prefix = str8_lit_comp("tide_network_event_queue_");

internal M_Event_Queue *m_event_queue_alloc_(M_Event_Queue_Params *params);
#define m_event_queue_alloc(...) m_event_queue_alloc_(&(M_Event_Queue_Params){.memory_size = m_event_queue_default_size, .memory_name_prefix = m_event_queue_default_name_prefix, .memory_name_identifier = str8f(scratch.arena, "%I32u", get_process_info()->pid), __VA_ARGS__})
internal void           m_event_queue_release(M_Event_Queue *queue);
internal M_Event_Queue *m_event_queue_open_(M_Event_Queue_Params *params);
#define m_event_queue_open(...) m_event_queue_open_(&(M_Event_Queue_Params){.memory_size = m_event_queue_default_size, .memory_name_prefix = m_event_queue_default_name_prefix, .memory_name_identifier = str8f(scratch.arena, "%I32u", get_process_info()->pid), __VA_ARGS__})
internal void           m_event_queue_close(M_Event_Queue *queue);

internal void           m_event_enqueue(M_Event_Queue *queue, M_Event *event);
internal void           m_event_dequeue(M_Event_Queue *queue, M_Event *event);
internal bool32         m_event_try_enqueue(M_Event_Queue *queue, M_Event *event);
internal bool32         m_event_try_dequeue(M_Event_Queue *queue, M_Event *event);


/////////////////////
// Traceroute Cache

// NOTE(fbt): this is currently a preliminary brainstorm.
// the actual layout for traceroute cache can take a number
// of different patterns, so I'm putting of designing the structure
// of this until I know what my access pattern is going to be.

typedef struct M_Traceroute_Data M_Traceroute_Data;
struct M_Traceroute_Data
{
    // links
    M_Traceroute_Data *next;
    M_Traceroute_Data *prev;

    // measurement info
    f32 rtt;
    Date_Time timestamp;
};

typedef struct M_Traceroute_Hop M_Traceroute_Hop;
struct M_Traceroute_Hop
{
    // links
    M_Traceroute_Hop *first;
    M_Traceroute_Hop *last;
    M_Traceroute_Hop *next;
    M_Traceroute_Hop *prev;

    // hops
    M_Traceroute_Data *data_first;
    M_Traceroute_Data *data_last;

    // network endpoint info
    NET_Endpoint endpoint;
    String8 domain;
};

/////////////////////
// Main State Types

typedef struct M_Ctrl_State M_Ctrl_State;
struct M_Ctrl_State
{
    M_Traceroute_Hop *root_hop;
};

#endif // MEASUREMENT_ENGINE_CTRL_H
