// Copyright (c) Frances Telfar
// Licensed under the PolyForm Noncommercial License (https://polyformproject.org/licenses/noncommercial/1.0.0)

/////////////////////////////////////////
// @per_os_impl System DNS Info

internal NET_Endpoint_List
dns_get_local_nameserver_endpoints(Arena *arena)
{
    NET_Endpoint_List result = {0};
    Temp scratch = scratch_begin(&arena, 1);

    u32 i = 0;
    DWORD ret = 0;

    ULONG flags = GAA_FLAG_SKIP_UNICAST | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST;
    ULONG family = AF_UNSPEC;
    LPVOID lpMsgBuf = 0;
    PIP_ADAPTER_ADDRESSES pAddresses = 0;
    ULONG bufferSize = Kilobytes(16);
    ULONG Iterations = 0;

    PIP_ADAPTER_ADDRESSES pCurrAddresses = 0;
    PIP_ADAPTER_UNICAST_ADDRESS pUnicast = 0;
    PIP_ADAPTER_ANYCAST_ADDRESS pAnycast = 0;
    PIP_ADAPTER_MULTICAST_ADDRESS pMulticast = 0;
    PIP_ADAPTER_DNS_SERVER_ADDRESS pDns = 0;
    PIP_ADAPTER_PREFIX pPrefix = 0;

    do {
        pAddresses = (PIP_ADAPTER_ADDRESSES)push_array(scratch.arena, u8, bufferSize);
        ret = GetAdaptersAddresses(family, flags, 0, pAddresses, &bufferSize);
        Iterations++;
    } while ((ERROR_BUFFER_OVERFLOW == ret) && (Iterations < 3));

    if (NO_ERROR == ret) {
        pCurrAddresses = pAddresses;
        for(IP_ADAPTER_ADDRESSES *adapter = pAddresses; adapter != 0; adapter = adapter->Next)
        {
            if(adapter->OperStatus != IfOperStatusUp || adapter->IfType == IF_TYPE_SOFTWARE_LOOPBACK)
            {
                continue;
            }

            for(IP_ADAPTER_DNS_SERVER_ADDRESS *server = adapter->FirstDnsServerAddress; server != 0; server = server->Next)
            {
                SOCKADDR_STORAGE address = {0};
                MemoryCopy(&address, server->Address.lpSockaddr, server->Address.iSockaddrLength);
                
                NET_Endpoint ep = {0};
                w32_net_endpoint_from_sockaddr_storage(&ep, &address);
                ep.port = 53;

                bool32 is_duplicate = 0;
                for(NET_Endpoint_Node *n = result.first; n != 0 && !is_duplicate; n = n->next)
                {
                    is_duplicate = MemoryMatchStruct(&n->v, &ep);
                }
                if(!is_duplicate)
                {
                    NET_Endpoint_Node *node = push_array(arena, NET_Endpoint_Node, 1);
                    node->v = ep;
                    SLLQueuePush(result.first, result.last, node);
                    result.count += 1;
                }
            }
        }
    }

    scratch_end(scratch);
    return result;
}
