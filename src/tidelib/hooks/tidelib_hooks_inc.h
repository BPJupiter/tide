// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef TIDELIB_HOOKS_INC_H
#define TIDELIB_HOOKS_INC_H

#include "tidelib/hooks/tidelib_hooks.h"

#if OS_WINDOWS
# include "tidelib/hooks/win32/tidelib_hooks_win32.h"
#elif OS_LINUX
# include "tidelib/hooks/win32/tidelib_hooks_linux.h"
#else
# error Network API hooks not specified for this target.
#endif

#endif // TIDELIB_HOOKS_H
