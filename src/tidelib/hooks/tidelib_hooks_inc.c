// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#include "tidelib/hooks/tidelib_hooks.c"

#if OS_WINDOWS
# include "tidelib/hooks/win32/tidelib_hooks_win32.c"
#elif OS_LINUX
# include "tidelib/hooks/win32/tidelib_hooks_linux.c"
#else
# error Network API hooks not specified for this target.
#endif
