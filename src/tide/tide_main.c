// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//////////////////////////////////////
//~fbt: Pushing for an ALPHA 0.1.0 release TODO notes:
//
//- measurement_engine:
// [ ] per-function toggles
// [ ] measure subprocesses by hooking NtCreateUserProcess

////////////////////
// Build Options

#define BUILD_TITLE "TIDE"
#define OS_FEATURE_GRAPHICAL 1
#define ARENA_TABLE_DEBUG BUILD_DEBUG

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
#include "measurement_engine/measurement_engine_inc.h"
#include "font_cache/font_cache.h"
#include "draw/draw.h"
#include "ui/ui_inc.h"
#include "tide/tide_inc.h"

#include "base/base_inc.c"
#include "win32/win32_inc.c"
#include "hooks/hooks_inc.c"
#include "shell/shell_inc.c"
#include "net/net_inc.c"
#include "window_manager/window_manager_inc.c"
#include "measurement_engine/measurement_engine_inc.c"
#include "font_provider/font_provider_inc.c"
#include "render/render_inc.c"
#include "font_cache/font_cache.c"
#include "draw/draw.c"
#include "ui/ui_inc.c"
#include "tide/tide_inc.c"

#define SCREEN_WIDTH 1600
#define SCREEN_HEIGHT 900

//#define BACKGROUND_COLOR     v4f32(0.02f, 0.04f, 0.12f, 1.f)
//#define BOX_BACKGROUND_COLOR v4f32(0.1f, 0.1f, 0.1f, 1.f)
//#define DROP_SHADOW_COLOR    v4f32(0.1f, 0.01f, 0.01f, 1.f)
//#define TEXT_COLOR           v4f32(0.9f, 0.9f, 0.9f, 1.f)

//////////////////////////
// Per-Frame Entry Point

internal bool32
frame(void)
{
    ti_frame();
    return ti_state->quit;
}

internal void
entry_point(Cmd_Line *cmdline)
{
    ti_init(cmdline);

    for(bool32 quit = 0; !quit;)
    {
        quit = update();
    }
}
