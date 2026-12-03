// FUN_0202820c - readable. matched: src/arm9/FUN_0202820c.c
/* Resolve a host name and populate the static BSD hostent structure with its IPv4 address. */
#include "psz_nns_arm_v4.h"

void *SOC_GetHostByName(const char *host_name)
{
    u32 resolved_ip = SOCL_GetHostByName4(host_name);

    if (!resolved_ip)
        return 0;
    MI_CpuFill8(g_SocHostNameBuf, 0, SOC_HOST_NAME_BUF_SIZE);
    STD_CopyLString4(g_SocHostNameBuf, host_name, SOC_HOST_NAME_BUF_SIZE);
    g_SocGlobalWork.h_name = g_SocHostNameBuf;
    g_SocGlobalWork.h_aliases = 0;
    g_SocGlobalWork.h_addrtype = SOC_AF_INET_V4;
    g_SocGlobalWork.h_length = SOC_IPV4_ADDR_LEN;
    g_SocGlobalWork.h_addr_list = g_SocHostEntAddrList;
    g_SocGlobalWork.addr_list_first = g_SocHostEntIpPtr;
    g_SocGlobalWork.addr_list_null = 0;
    g_SocGlobalWork.hostent_ip_be = NNS4_SWAP32(resolved_ip);
    return g_SocHostEntPtr;
}
