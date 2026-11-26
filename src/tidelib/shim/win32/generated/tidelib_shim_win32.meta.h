// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

#ifndef TIDELIB_SHIM_WIN32_META_H
#define TIDELIB_SHIM_WIN32_META_H

#define TL_NetworkFunction_XList \
X(tl_w32_send_os_true, tl_w32_send_os_hook)\
X(tl_w32_recv_os_true, tl_w32_recv_os_hook)\

global W32_send_Type *tl_w32_send_os_true = send;
global W32_recv_Type *tl_w32_recv_os_true = recv;
internal int tl_w32_send_os_hook(SOCKET s, const char *buf, int len, int flags);
internal int tl_w32_recv_os_hook(SOCKET s, char *buf, int len, int flags);
#endif // TIDELIB_SHIM_WIN32_META_H
