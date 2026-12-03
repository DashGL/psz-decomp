// FUN_02028170 - readable. matched: src/arm9/FUN_02028170.c
/* Transmit data to an optional IPv4 destination address converted from network byte order. */
#include <psz_nns_arm_v2.h>

s32 SOC_SendTo(s32 sock_fd, s32 buf, s32 len, s32 flags, SocSockAddrIn *to_addr)
{
    u32 host_ip;
    u16 host_port;

    if (to_addr) {
        u16 net_port = to_addr->port;
        u32 net_ip = to_addr->addr;
        host_port = NNS2_SWAP16(net_port);
        host_ip = NNS2_SWAP32(net_ip);
    } else {
        host_port = 0;
        host_ip = 0;
    }
    return SOCL_WriteTo(sock_fd, buf, len, host_port, host_ip, flags);
}
