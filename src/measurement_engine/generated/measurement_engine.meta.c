// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

//- GENERATED CODE

C_LINKAGE_BEGIN
OperatingSystem m_network_function_kind_os_table[15] =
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
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Windows,
OperatingSystem_Linux,
OperatingSystem_Linux,
};

C_LINKAGE_END

internal String8
m_string_from_network_function_kind(M_NetworkFunctionKind v)
{
String8 result = str8_lit("<Unknown M_NetworkFunctionKind>");
switch(v)
{
default:{}break;
case M_NetworkFunctionKind_Win32send:{result = str8_lit("send");}break;
case M_NetworkFunctionKind_Win32sendto:{result = str8_lit("sendto");}break;
case M_NetworkFunctionKind_Win32WSASend:{result = str8_lit("WSASend");}break;
case M_NetworkFunctionKind_Win32WSASendTo:{result = str8_lit("WSASendTo");}break;
case M_NetworkFunctionKind_Win32recv:{result = str8_lit("recv");}break;
case M_NetworkFunctionKind_Win32recvfrom:{result = str8_lit("recvfrom");}break;
case M_NetworkFunctionKind_Win32WSARecv:{result = str8_lit("WSARecv");}break;
case M_NetworkFunctionKind_Win32WSARecvFrom:{result = str8_lit("WSARecvFrom");}break;
case M_NetworkFunctionKind_Win32getaddrinfo:{result = str8_lit("getaddrinfo");}break;
case M_NetworkFunctionKind_Win32GetAddrInfoW:{result = str8_lit("GetAddrInfoW");}break;
case M_NetworkFunctionKind_Win32GetAddrInfoExA:{result = str8_lit("GetAddrInfoExA");}break;
case M_NetworkFunctionKind_Win32GetAddrInfoExW:{result = str8_lit("GetAddrInfoExW");}break;
case M_NetworkFunctionKind_Linuxsend:{result = str8_lit("send");}break;
case M_NetworkFunctionKind_Linuxrecv:{result = str8_lit("recv");}break;
}
return result;
}

