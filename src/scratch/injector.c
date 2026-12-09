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

#define BACKGROUND_COLOR     v4f32(0.02f, 0.04f, 0.12f, 1.f)
#define BOX_BACKGROUND_COLOR v4f32(0.1f, 0.1f, 0.1f, 1.f)
#define DROP_SHADOW_COLOR    v4f32(0.1f, 0.01f, 0.01f, 1.f)
#define TEXT_COLOR           v4f32(0.9f, 0.9f, 0.9f, 1.f)

/////////////
// Globals

typedef struct Event_Node Event_Node;
struct Event_Node
{
    Event_Node *next;
    TL_Request_Bundle bundle;
};

typedef struct Event_List Event_List;
struct Event_List
{
    Event_Node *first;
    Event_Node *last;
    u64 count;
};

typedef struct Program_State Program_State;
struct Program_State
{
    WM_Window os_window;
    R_Handle r_window;
    DR_Bucket *draw_bucket;
    UI_State *ui;
    UI_Scroll_Pt2 scroll_pos;
    UI_Event_List ui_events;
    FNT_Tag font;
    f32 font_size;
    f64 frame_dt;

    Arena *event_arena;
    Event_List events;
};

global Program_State *pstate = 0;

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
    pstate->frame_dt = 1.f / target_hz;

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
        ui_event_list_push(scratch.arena, &pstate->ui_events, &ui_event);
    }

    dr_begin_frame(pstate->font);
    ui_select_state(pstate->ui);

    /////////////////////
    // gather events
    //
    Event_Node *try = push_array(scratch.arena, Event_Node, 1);
    for(;tl_try_dequeue(network_event_queue, &try->bundle);)
    {
        Event_Node *event = push_array(pstate->event_arena, Event_Node, 1);
        MemoryCopyStruct(event, try);
        SLLQueuePush(pstate->events.first, pstate->events.last, event);
    }
    

    //////////////
    // begin ui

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
    
    ui_begin_build(pstate->os_window, &pstate->ui_events, &icon_info, &theme, &animation_info, pstate->frame_dt, pstate->frame_dt);
    ui_push_font(pstate->font);
    ui_push_font_size(pstate->font_size);
    ui_push_text_padding(floor_f32(pstate->font_size * 0.3f));
    
    //////////////
    // build UI
    
    Rng2f32 window_rect = wm_rect_from_window(pstate->os_window);

    ui_set_next_flags(UI_BoxFlag_ViewScrollY|UI_BoxFlag_AllowOverflowY|UI_BoxFlag_ViewClamp);
    UI_PaneF(r2f32p(30, 30, 30+ui_top_font_size()*100, ui_top_font_size()*60), "###ctx_dev_menu")
    {
        for(Event_Node *event = pstate->events.first; event != 0; event = event->next)
        {
            ui_labelf("network function: %S", tl_string_from_network_function_kind(event->bundle.network_function_kind));
        }
    }

    ui_end_build();

    /////////////////
    // draw UI
    //
    pstate->draw_bucket = dr_bucket_make();
    DR_BucketScope(pstate->draw_bucket)
    {
        // fill background color
        dr_rect(wm_client_rect_from_window(pstate->os_window), BACKGROUND_COLOR, 0, 0, 0);

        // recurse & draw
        for(UI_Box *box = ui_root_from_state(pstate->ui); !ui_box_is_nil(box);)
        {
            // get recursion
            UI_Box_Rec rec = ui_box_rec_df_post(box, &ui_nil_box);

            // draw drop shadow
            if(box->flags & UI_BoxFlag_DrawDropShadow)
            {
                Rng2f32 drop_shadow_rect = shift_2f32(pad_2f32(box->rect, 8), v2f32(4, 4));
                R_Rect2D_Inst *inst = dr_rect(drop_shadow_rect, DROP_SHADOW_COLOR, 0.8f, 0, 8.f);
            }

            // draw background
            if(box->flags & UI_BoxFlag_DrawBackground)
            {
                Rng2f32 box_bg_rect = r2f32p(box->rect.x0 + box->visual_margin.x,
                                             box->rect.y0 + box->visual_margin.y,
                                             box->rect.x1 - box->visual_margin.x,
                                             box->rect.y1 - box->visual_margin.y);

                // draw background
                R_Rect2D_Inst *inst = dr_rect(pad_2f32(box_bg_rect, 1.f),
                                              BOX_BACKGROUND_COLOR, 0, 0, 1.f);
            }

            // draw string
            if(box->flags & UI_BoxFlag_DrawText)
            {
                Vec2f32 text_position = ui_box_text_position(box);
                dr_text(pstate->font, 14.f, 0, 0,
                        FNT_RasterFlag_Smooth|FNT_RasterFlag_Hinted,
                        text_position,
                        TEXT_COLOR,
                        box->string);
            }

            // push clip
            if(box->flags & UI_BoxFlag_Clip)
            {
                Rng2f32 top_clip = dr_top_clip();
                Rng2f32 new_clip = pad_2f32(box->rect, -1);
                if(top_clip.x1 != 0 || top_clip.y1 != 0)
                {
                    new_clip = intersect_2f32(new_clip, top_clip);
                }
                dr_push_clip(new_clip);
            }

            // pop
            {
                s32 pop_idx = 0;
                for(UI_Box *b = box; !ui_box_is_nil(b) && pop_idx <= rec.pop_count; b = b->parent)
                {
                    pop_idx += 1;
                    if(b == box && rec.push_count != 0)
                    {
                        continue;
                    }

                    // pop clips
                    if(b->flags & UI_BoxFlag_Clip)
                    {
                        dr_pop_clip();
                    }

                    // draw border
                    if(b->flags & UI_BoxFlag_DrawBorder)
                    {
                        Vec4f32 border_color = v4f32(0.f, 0.f, 0.f, 1.f);
                        Rng2f32 b_border_rect = r2f32p(b->rect.x0 - 1.f + b->visual_margin.x,
                                                       b->rect.y0 - 1.f + b->visual_margin.y,
                                                       b->rect.x1 + 1.f - b->visual_margin.x,
                                                       b->rect.y1 + 1.f - b->visual_margin.y);
                        R_Rect2D_Inst *inst = dr_rect(b_border_rect, border_color, 0, 1.f, 1.f);

                        // hover effect
                        if(b->flags & UI_BoxFlag_DrawHotEffects)
                        {
                            Vec4f32 color = ui_color_from_tags_key_name(box->tags_key, s("hover"));
                            if(ui_key_match(b->key, ui_key_zero()) || !ui_key_match(b->key, ui_hot_key()))
                            {
                                color.w *= b->hot_t;
                            }
                            color.w *= 0.01f;
                            R_Rect2D_Inst *inst = dr_rect(b_border_rect, color, 1.f, 1.f, 1.f);
                        }
                    }
                }
            }
        
            box = rec.next;
        }
    }
    
    r_begin_frame();
    r_window_begin_frame(pstate->os_window, pstate->r_window);
    dr_submit_bucket(pstate->os_window, pstate->r_window, pstate->draw_bucket);
    r_window_end_frame(pstate->os_window, pstate->r_window);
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
    pstate = push_array(arena, Program_State, 1);
    pstate->event_arena = arena_alloc();
    pstate->os_window = wm_window_open(r2f32p(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT),
                                      WM_WindowFlag_UseDefaultPosition,
                                      s("Network Events"));
    pstate->r_window = r_window_equip(pstate->os_window);
    pstate->ui = ui_state_alloc();
    pstate->font = fnt_tag_from_path(s("P:/tide/data/Inconsolata-Regular.ttf"));
    pstate->font_size = 16.f;

    // first paint
    wm_window_first_paint(pstate->os_window);
    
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
