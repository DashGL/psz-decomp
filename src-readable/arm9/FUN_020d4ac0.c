// FUN_020d4ac0 - readable. matched: src/arm9/FUN_020d4ac0.c
/* Build and send an unreliable GT2 Closed notification packet to a remote endpoint. */
#include "psz_upper_v8.h"

s32 Gti2_SendClosed(Gti2Socket *sock, u32 ip, u16 port)
{
    u16 vdp_len;
    u8 pkt[6];
    s32 offset = 0;
    if (sock->protocol_type == GTI2_PROTO_VDP) {
        vdp_len = GTI2_VDP_HDR_CLOSED;
        __memcpy(pkt, &vdp_len, 2);
        offset += 2;
    }
    __memcpy(pkt + offset, g_Gti2MagicBytes, GTI2_MAGIC_LEN);
    pkt[offset + 2] = GTI2_PKT_CLOSED;
    if (Gti2_SocketSend(sock, ip, port, pkt, offset + 3) == 0)
        return 0;
    return 1;
}
