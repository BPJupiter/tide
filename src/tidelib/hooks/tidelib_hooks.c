// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////
// Generated Code

#include "generated/tidelib_hooks.meta.c"

//////////////////////////
// Core Hook Function Logic

TL_CORE_HOOK_FUNCTION_DEF(null)
{
    return 0;
}

TL_CORE_HOOK_FUNCTION_DEF(send)
{
    Temp scratch = scratch_begin(0, 0);
    
    u64 result = 0;
    String8 network_function = tl_string_from_network_function_kind(bundle->network_function_kind);
    String8 src = net_string_from_endpoint(scratch.arena, bundle->source_endpoint);
    String8 dst = net_string_from_endpoint(scratch.arena, bundle->target_endpoint);
    String8 protocol = bundle->protocol == NET_Protocol_TCP ? s("TCP") : s("UDP");
    sh_message(0, str8f(scratch.arena, "send : %S", network_function), str8f(scratch.arena, "Src: %S\nDst: %S\nProtocol: %S\nPayload: %I64u bytes", src, dst, protocol, bundle->payloads.first->string.size));

    // @Todo: construct and push event bundle into input ring buffer
    // @Todo: grab result bundle from output ring buffer and return

    scratch_end(scratch);
    return result;
}

TL_CORE_HOOK_FUNCTION_DEF(recv)
{
    Temp scratch = scratch_begin(0, 0);

    u64 result = 0;
    String8 network_function = tl_string_from_network_function_kind(bundle->network_function_kind);
    String8 src = net_string_from_endpoint(scratch.arena, bundle->source_endpoint);
    String8 dst = net_string_from_endpoint(scratch.arena, bundle->target_endpoint);
    String8 protocol = bundle->protocol == NET_Protocol_TCP ? s("TCP") : s("UDP");
    sh_message(0, str8f(scratch.arena, "recv : %S", network_function), str8f(scratch.arena, "Src: %S\nDst: %S\nProtocol: %S\nPayload: %I64u bytes", src, dst, protocol, bundle->payloads.first->string.size));

    scratch_end(scratch);
    return result;
}

