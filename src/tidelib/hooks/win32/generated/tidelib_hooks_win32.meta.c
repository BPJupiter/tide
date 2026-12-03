// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

internal TL_NetworkFunctionKind
tl_w32_network_function_kind_from_hook(String8 hook_name)
{
TL_NetworkFunctionKind result = 0;
if(0) {}
else if(str8_match(hook_name, s("tl_w32_hook__send"), 0)) { result = TL_NetworkFunctionKind_Win32send; }
else if(str8_match(hook_name, s("tl_w32_hook__sendto"), 0)) { result = TL_NetworkFunctionKind_Win32sendto; }
else if(str8_match(hook_name, s("tl_w32_hook__WSASend"), 0)) { result = TL_NetworkFunctionKind_Win32WSASend; }
else if(str8_match(hook_name, s("tl_w32_hook__WSASendTo"), 0)) { result = TL_NetworkFunctionKind_Win32WSASendTo; }
else if(str8_match(hook_name, s("tl_w32_hook__recv"), 0)) { result = TL_NetworkFunctionKind_Win32recv; }
else if(str8_match(hook_name, s("tl_w32_hook__recvfrom"), 0)) { result = TL_NetworkFunctionKind_Win32recvfrom; }
else if(str8_match(hook_name, s("tl_w32_hook__WSARecv"), 0)) { result = TL_NetworkFunctionKind_Win32WSARecv; }
else if(str8_match(hook_name, s("tl_w32_hook__WSARecvFrom"), 0)) { result = TL_NetworkFunctionKind_Win32WSARecvFrom; }
return result;
}
