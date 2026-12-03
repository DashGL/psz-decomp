// FUN_0202803c - readable. matched: src/arm9/FUN_0202803c.c
/* Connect a socket to a remote IPv4 address and port converted from network byte order. */
#include <psz_nns_arm_v2.h>

s32 SOC_Connect(s32 sock_fd, SocSockAddrIn *addr)
{
    u16 net_port = addr->port;
    u32 net_ip = addr->addr;

    return SOCL_Connect(sock_fd, NNS2_SWAP16(net_port), NNS2_SWAP32(net_ip));
}
