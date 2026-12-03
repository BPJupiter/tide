// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

C_LINKAGE_BEGIN
OperatingSystem tl_network_function_kind_os_table[11] =
{
OperatingSystem_Null,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Linux,
OperatingSystem_Linux,
};

TL_HookKind tl_network_function_kind_hook_kind_table[11] =
{
TL_HookKind_Null,
TL_HookKind_Send,
TL_HookKind_Send,
TL_HookKind_Send,
TL_HookKind_Send,
TL_HookKind_Recv,
TL_HookKind_Recv,
TL_HookKind_Recv,
TL_HookKind_Recv,
TL_HookKind_Send,
TL_HookKind_Recv,
};

C_LINKAGE_END

internal String8
tl_string_from_network_function_kind(TL_NetworkFunctionKind v)
{
String8 result = str8_lit("<Unknown TL_NetworkFunctionKind>");
switch(v)
{
default:{}break;
case TL_NetworkFunctionKind_Win32send:{result = str8_lit("send");}break;
case TL_NetworkFunctionKind_Win32sendto:{result = str8_lit("sendto");}break;
case TL_NetworkFunctionKind_Win32WSASend:{result = str8_lit("WSASend");}break;
case TL_NetworkFunctionKind_Win32WSASendTo:{result = str8_lit("WSASendTo");}break;
case TL_NetworkFunctionKind_Win32recv:{result = str8_lit("recv");}break;
case TL_NetworkFunctionKind_Win32recvfrom:{result = str8_lit("recvfrom");}break;
case TL_NetworkFunctionKind_Win32WSARecv:{result = str8_lit("WSARecv");}break;
case TL_NetworkFunctionKind_Win32WSARecvFrom:{result = str8_lit("WSARecvFrom");}break;
case TL_NetworkFunctionKind_Linuxsend:{result = str8_lit("send");}break;
case TL_NetworkFunctionKind_Linuxrecv:{result = str8_lit("recv");}break;
}
return result;
}

