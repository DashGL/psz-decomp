// FUN_020c76cc - readable. matched: src/arm9/FUN_020c76cc.c
/* Populate and return the static hostent descriptor for localhost using SOC_GetHostID. */
#include "psz_upper_v2.h"

void *GsSocket_GetLocalHost(void)
{
    g_GsLocalHostState.host_name = &g_GsLocalHostName;
    g_GsLocalHostState.aliases = &g_GsGlobalAlloc;
    g_GsLocalHostState.addr_type = GS_SOCK_AF_INET;
    g_GsLocalHostState.addr_len = 0;
    g_GsLocalHostState.addr_list = &g_GsLocalHostAddrList;
    g_GsLocalHostState.local_ip = 0;
    Soc_HtoNlToPtr(Soc_GetHostId(), &g_GsLocalHostIpSlot);
    if (!g_GsLocalHostState.local_ip)
        return 0;
    g_GsLocalHostState.primary_addr_ptr = &g_GsLocalHostIpSlot;
    g_GsLocalHostState.addr_len = GS_SOCK_IP4_LEN;
    g_GsLocalHostState.addr_list_term = 0;
    return &g_GsLocalHostEnt;
}
