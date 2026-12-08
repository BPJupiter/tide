// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

////////////////////
// Build Options

#define BUILD_TITLE "INJECTOR"
#define OS_FEATURE_GRAPHICAL 1

//////////////
// Includes

#include "base/base_inc.h"
#include "win32/win32_inc.h"
#include "hooks/hooks_inc.h"
#include "shell/shell_inc.h"
#include "net/net_inc.h"
#include "window_manager/window_manager_inc.h"
#include "font_provider/font_provider_inc.h"
#include "render/render_inc.h"
#include "font_cache/font_cache.h"
#include "draw/draw.h"
#include "ui/ui_inc.h"
#include "tidelib/tidelib_inc.h"

#include "base/base_inc.c"
#include "win32/win32_inc.c"
#include "hooks/hooks_inc.c"
#include "shell/shell_inc.c"
#include "net/net_inc.c"
#include "window_manager/window_manager_inc.c"
#include "font_provider/font_provider_inc.c"
#include "render/render_inc.c"
#include "font_cache/font_cache.c"
#include "draw/draw.c"
#include "ui/ui_inc.c"
#include "tidelib/tidelib_inc.c"

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900

/////////////
// Globals

typedef struct Program_State Program_State;
struct Program_State
{
    WM_Window os_window;
    R_Handle r_window;
    UI_Scroll_Pt2 scroll_pos;
    UI_Event_List ui_events;
    f64 frame_dt;
};

global Program_State *state = 0;

//////////////////////////
// Per-Frame Entry Point

internal bool32
frame(void)
{
    ProfBeginFunction();
    bool32 quit = 0;
    Temp scratch = scratch_begin(0, 0);

    /////////////////
    // get events from the OS
    //
    WM_Event_List wm_events = wm_get_events(scratch.arena, 0);

    ////////////////////
    // pick target hz
    f32 target_hz = wm_get_system_info()->default_refresh_rate;

    ////////////////////
    // target hz -> delta time
    state->frame_dt = 1.f / target_hz;

    ///////////////////
    // consume events
    for(WM_Event *wm_event = wm_events.first; wm_event != 0; wm_event = wm_event->next)
    {
        UI_Event ui_event = {0};
        UI_EventKind kind = UI_EventKind_Null;
        switch(wm_event->kind)
        {
            default:{}break;
            case WM_EventKind_Press:     {kind = UI_EventKind_Press;}break;
            case WM_EventKind_Release:   {kind = UI_EventKind_Release;}break;
            case WM_EventKind_MouseMove: {kind = UI_EventKind_MouseMove;}break;
            case WM_EventKind_Text:      {kind = UI_EventKind_Text;}break;
            case WM_EventKind_Scroll:    {kind = UI_EventKind_Scroll;}break;
        }
        if(wm_event->kind == WM_EventKind_WindowClose)
        {
            quit = 1;
            break;
        }

        ui_event.kind         = kind;
        ui_event.key          = wm_event->key;
        ui_event.modifiers    = wm_event->modifiers;
        ui_event.string       = wm_event->character ? str8_from_32(ui_build_arena(), str32(&wm_event->character, 1)) : str8_zero();
        ui_event.paths        = str8_list_copy(ui_build_arena(), &wm_event->strings);
        ui_event.pos          = wm_event->pos;
        ui_event.delta_2f32   = wm_event->delta;
        ui_event.timestamp_us = wm_event->timestamp_us;
        ui_event_list_push(scratch.arena, &state->ui_events, &ui_event);
    }


    // grab info
    Rng2f32 window_rect = wm_rect_from_window(state->os_window);

    // build ui
    UI_Scroll_List_Row_Block_Array row_blocks = {0};
    UI_Icon_Info icon_info = {0};
    UI_Theme theme = {0};
    UI_Animation_Info animation_info = {0};
    {
        animation_info.hot_animation_rate     = 1.f;
        animation_info.active_animation_rate  = 1.f;
        animation_info.focus_animation_rate   = 1.f;
        animation_info.tooltip_animation_rate = 1.f;
        animation_info.menu_animation_rate    = 1.f;
        animation_info.scroll_animation_rate  = 1.f;
    }
    // begin ui
    ui_begin_build(state->os_window, &state->ui_events, &icon_info, &theme, &animation_info, state->frame_dt, state->frame_dt);

    Rng1s64 visible_row_rng = {0};
    UI_Scroll_List_Params scroll_list_params = {0};
    {
        scroll_list_params.flags         = UI_ScrollListFlag_All;
        scroll_list_params.row_height_px = 20.f;
        scroll_list_params.dim_px        = dim_2f32(window_rect);
        scroll_list_params.cursor_range  = r2s64(v2s64(0, 0), v2s64(0, 0));
        scroll_list_params.item_range    = r1s64(0, 10);
        scroll_list_params.cursor_min_is_empty_selection[Axis2_Y] = 1;
        scroll_list_params.row_blocks    = row_blocks;
    }
    UI_Scroll_List_Signal scroll_list_sig = {0};
    UI_ScrollList(&scroll_list_params, &state->scroll_pos.y,
                  0,
                  0,
                  &visible_row_rng,
                  &scroll_list_sig)
    {
        UI_Box *row_box = ui_build_box_from_stringf(UI_BoxFlag_Clickable, "row");
        ui_box_equip_display_string(row_box, s("I'm a box"));
    }

    ui_end_build();
    
    // begin frame
    dr_begin_frame(fnt_tag_zero());
    DR_Bucket *bucket = dr_bucket_make();
    
    r_begin_frame();
    r_window_begin_frame(state->os_window, state->r_window);
    dr_submit_bucket(state->os_window, state->r_window, bucket);
    r_window_end_frame(state->os_window, state->r_window);
    r_end_frame();

    return quit;
}

internal void
entry_point(Cmd_Line *cmdline)
{
    Temp scratch = scratch_begin(0, 0);

    if(cmdline->inputs.node_count == 0)
    {
        fprintf(stderr, "ERROR: No exe given\n");
        goto exit;
    }

    // create suspended child process
    String8 exe = cmdline->inputs.first->string;
    String8 dll_path = s("P:/tide/build/tidelib.dll");
    HK_Process_Info process = hk_parent_create_process_with_dll(exe, str8_zero(), str8_zero(), dll_path);

    // initialise shared memory
    String8 shared_memory_name = str8f(scratch.arena, TL_SHARED_MEMORY_NAME_PREFIX "_%I32u", process.pid);

    Shared_Memory memory = shared_memory_alloc(TL_SHARED_MEMORY_SIZE, shared_memory_name);
    void *placeholder = reserve_memory_placeholders(TL_SHARED_MEMORY_SIZE*2, TL_SHARED_MEMORY_SIZE);
    void *base = shared_memory_view_replace_placeholder(memory, placeholder, r1u64(0, TL_SHARED_MEMORY_SIZE), AccessFlag_Read|AccessFlag_Write);
    shared_memory_view_replace_placeholder(memory, (void *)((u8 *)placeholder + TL_SHARED_MEMORY_SIZE), r1u64(0, TL_SHARED_MEMORY_SIZE), AccessFlag_Read|AccessFlag_Write);

    MemoryZero(base, TL_SHARED_MEMORY_SIZE);

    network_event_queue = (TL_Shared_Queue *)base;
    network_event_queue->slot_count = (TL_SHARED_MEMORY_SIZE - sizeof(TL_Shared_Queue))/sizeof(TL_Queue_Slot);

    // initialise graphical state and create window
    Arena *arena = arena_alloc();
    state = push_array(arena, Program_State, 1);
    state->os_window = wm_window_open(r2f32p(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT),
                                      WM_WindowFlag_UseDefaultPosition,
                                      s("Network Events"));
    state->r_window = r_window_equip(state->os_window);
    wm_window_first_paint(state->os_window);

    // begin execution of child process
    hk_parent_start_process_with_hooks(process);

    for(;!update();)
        
#if 0
    TL_Request_Bundle bundle = {0};
    for(;;)
    {
        tl_dequeue(network_event_queue, &bundle);
        fprintf(stdout, "%.*s\n", str8_varg(tl_string_from_network_function_kind(bundle.network_function_kind)));
    }
#endif
    
 exit:;
    scratch_end(scratch);
}
