// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

///////////////////
// Build Options

#define BUILD_TITLE "TIDELIB"
#define BUILD_DYNAMIC_LIBRARY 1

//////////////////
// Includes

#include "base/base_inc.h"
#include "win32/win32_inc.h"
#include "shell/shell_inc.h"
#include "net/net_inc.h"
#include "hooks/hooks_inc.h"
#include "measurement_engine/measurement_engine_inc.h"
#include "tidelib/tidelib_inc.h"

#include "base/base_inc.c"
#include "win32/win32_inc.c"
#include "shell/shell_inc.c"
#include "net/net_inc.c"
#include "hooks/hooks_inc.c"
#include "measurement_engine/measurement_engine_inc.c"
#include "tidelib/tidelib_inc.c"

///////////////////
// On Load/Unload Points

internal void
library_load_point(Cmd_Line *cmdline)
{
    tl_load_point(cmdline);
}

internal void
library_unload_point(void)
{
    tl_unload_point();
}
