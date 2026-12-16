#ifndef MEASUREMENT_ENGINE_USER_H
#define MEASUREMENT_ENGINE_USER_H

//////////////////
// Ctrl -> User Event Types

typedef enum M_EventKind
{
    M_EventKind_Null,
    M_EventKind_Error,

    // process creation
    M_EventKind_SpawnedChildProcess,

    // listening
    M_EventKind_StartedListening,
    M_EventKind_StoppedListening,

    // connection
    M_EventKind_OpenedConnection,
    M_EventKind_ClosedConnection,

    // sending and receiving
    M_EventKind_Send,
    M_EventKind_Recv,

    M_EventKind_COUNT,
} M_EventKind;

typedef struct M_Event M_Event;
struct M_Event
{
    // basic
    M_EventKind kind;
    u64 timestamp;

    // process information
    u32 pid;
    u32 tid;

    // bundle
    M_Socket socket;
    M_NetworkFunctionKind network_function_kind;
    NET_Protocol protocol;
    NET_Endpoint source_endpoint;
    NET_Endpoint target_endpoint;
    //String8_List payloads; // broken (no pointers in shared-memory, dummy!)

    struct {
        u8 str[256];
        u8 size;
    } string;
    OperatingSystem os;
};

typedef struct M_Event_Node M_Event_Node;
struct M_Event_Node
{
    M_Event_Node *next;
    M_Event v;
};

typedef struct M_Event_List M_Event_List;
struct M_Event_List
{
    M_Event_Node *first;
    M_Event_Node *last;
    u64 count;
};

typedef struct M_Event_Array M_Event_Array;
struct M_Event_Array
{
    M_Event *v;
    u64 count;
};

/////////////////////
// Event Construction Helpers

internal M_Event m_event_make(void);
internal M_Event_Array m_event_array_from_list(Arena *arena, M_Event_List events);

#endif // MEAUSREMENT_ENGINE_USER_H
