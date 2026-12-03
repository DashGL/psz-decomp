// FUN_020d4a24 - readable. matched: src/arm9/FUN_020d4a24.c
/* Build and send an unreliable GT2 Nack packet covering a single serial or inclusive range. */
#include "psz_upper_v8.h"

s32 Gti2_SendNack(Gti2Connection *conn, u16 start_serial, u16 end_serial)
{
    u16 vdp_len;
    u8 pkt[9];
    s32 pkt_len = 0;
    if (conn->socket->protocol_type == GTI2_PROTO_VDP) {
        vdp_len = GTI2_VDP_HDR_NACK;
        __memcpy(pkt, &vdp_len, 2);
        pkt_len += 2;
    }
    __memcpy(pkt + pkt_len, g_Gti2MagicBytes, GTI2_MAGIC_LEN);
    pkt[pkt_len + 2] = GTI2_PKT_NACK;
    Gti2_WriteU16Be(pkt, pkt_len + 3, start_serial);
    pkt_len += 5;
    if (start_serial != end_serial) {
        Gti2_WriteU16Be(pkt, pkt_len, end_serial);
        pkt_len += 2;
    }
    if (Gti2_SendDatagram(conn, pkt, pkt_len) == 0)
        return 0;
    return 1;
}
