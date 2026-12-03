// FUN_02028010 - readable. matched: src/arm9/FUN_02028010.c
/* Bind a socket to the local port specified in a network-byte-order sockaddr structure. */
#include <psz_nns_arm_v2.h>

s32 SOC_Bind(s32 sock_fd, SocSockAddrIn *addr)
{
    u16 net_port = addr->port;

    return SOCL_Bind(sock_fd, NNS2_SWAP16(net_port));
}
