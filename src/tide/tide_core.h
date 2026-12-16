// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef TIDE_CORE_H
#define TIDE_CORE_H

///////////////////
// Generated Code

#include "generated/tide.meta.h"

///////////////////
// Main Program State

typedef struct TI_State TI_State;
struct TI_State
{
    // basics
    Arena *arena;
    bool32 quit;

    // view state
    WM_Window os_window;
    R_Handle r_window;
    UI_State *ui;

    UI_Theme *theme;
    UI_Scroll_Pt2 scroll_pos;
    FNT_Tag font;
    f32 font_size;
    
    UI_Event_List ui_events;
    DR_Bucket *draw_bucket;

    // measurement state
    String8 exe;
    String8 dll;
    Arena *u2c_arena;
    Arena *c2u_arena;
    M_Event_List u2c_events;
    M_Event_List c2u_events;
    String8 u2c_memory_id;
    String8 c2u_memory_id;
    M_Event_Queue *u2c_queue;
    M_Event_Queue *c2u_queue;

    // frame data
    f64 frame_dt;
};

////////////////////////////////
// Globals

global TI_State *ti_state = 0;

global bool32 DEV_draw_ui_text_pos = 0;

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900

#define BACKGROUND_COLOR     v4f32(0.02f, 0.04f, 0.12f, 1.f)
#define BOX_BACKGROUND_COLOR v4f32(0.1f, 0.1f, 0.1f, 1.f)
#define DROP_SHADOW_COLOR    v4f32(0.1f, 0.01f, 0.01f, 1.f)
#define TEXT_COLOR           v4f32(0.9f, 0.9f, 0.9f, 1.f)


//////////////////////////////
// Main Layer Top-Level Calls

internal void ti_init(Cmd_Line *cmdline);
internal void ti_frame(void);

#endif // TIDE_CORE_H
