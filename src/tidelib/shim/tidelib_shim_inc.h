// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#include "tidelib/shim/tidelib_shim.h"

#if OS_WINDOWS
# include "tidelib/shim/win32/tidelib_shim_win32.h"
#elif OS_LINUX
# include "tidelib/shim/win32/tidelib_shim_linux.h"
#else
# error Network API shim not specified for this target.
#endif

