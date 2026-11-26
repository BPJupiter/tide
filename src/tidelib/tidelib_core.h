// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

#ifndef TIDELIB_CORE_H
#define TIDELIB_CORE_H

///////////////////////
// Request Information Bundle

typedef struct TL_Request_Bundle TL_Request_Bundle;
struct TL_Request_Bundle
{
    NET_Endpoint source_endpoint;
    NET_Endpoint target_endpoint;
    u64 payload_size;
};

/////////////////////
// Generated Code

#include "generated/tidelib.meta.h"

typedef struct TL_Shared_Ring TL_Shared_Ring;
struct TL_Shared_Ring
{
    Ring ring;
    CondVar condvar;
};

////////////////////
// Top-Level Load Point

internal void tl_load_point(void);
internal void tl_unload_point(void);

#endif // TIDELIB_CORE_H
