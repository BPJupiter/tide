// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef TIDELIB_HOOKS_WIN32_H
#define TIDELIB_HOOKS_WIN32_H

/////////////////////
// Generated Code

#include "tidelib/hooks/win32/generated/tidelib_hooks_win32.meta.h"

////////////////////
// Socket Helpers

internal NET_Endpoint tl_w32_endpoint_from_sockaddr(const SOCKADDR *addr);
internal NET_Protocol tl_w32_protocol_from_socket(SOCKET s);


/////////////////////
// Thread Creation Helpers
internal DWORD WINAPI tl_w32_proxy__start_routine(LPVOID lpParam);



#endif // TIDELIB_HOOKS_WIN32_H
