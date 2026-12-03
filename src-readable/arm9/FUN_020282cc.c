// FUN_020282cc - readable. matched: src/arm9/FUN_020282cc.c
/* Populate out_addr with the host IPv4 address and bound local port in network byte order. */
#include "psz_nns_arm_v3.h"

s32 SOC_GetSockName(SoclSocket3 *sock, SocSockAddrIn3 *out_addr)
{
    u32 host_ip;
    s32 port_val;
    u16 local_port;

    if (!sock)
        return SOCL_ERR_ENETRESET;
    host_ip = SOCL_GetHostID(sock);
    port_val = NNS3_SOCL_LOCAL_PORT(sock);
    if (!host_ip)
        port_val = 0;
    local_port = NNS3_U16(port_val);
    out_addr->len = SOC_SOCKADDR_LEN;
    out_addr->family = SOC_AF_INET_V3;
    out_addr->port = NNS3_SWAP16_MASKED(local_port);
    out_addr->addr = NNS3_SWAP32(host_ip);
    return 0;
}
