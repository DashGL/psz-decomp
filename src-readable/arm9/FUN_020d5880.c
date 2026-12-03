// FUN_020d5880 - readable. matched: src/arm9/FUN_020d5880.c
/* Send a NATNeg UDP packet to the specified IPv4 address and host-order port. */
#include "psz_upper_v5.h"

s32 NatNeg_SendPacket(s32 sock, u32 ip_addr, s32 host_port, const void *payload, s32 length)
{
    GsSockAddrIn dest_addr;
    dest_addr.family = NATNEG_AF_INET;
    dest_addr.port = UPPER5_BSWAP16(host_port);
    dest_addr.addr = ip_addr;
    return GsSocket_SendTo(sock, payload, length, 0, &dest_addr, NATNEG_SOCKADDR_LEN);
}
