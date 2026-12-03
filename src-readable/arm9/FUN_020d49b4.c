// FUN_020d49b4 - readable. matched: src/arm9/FUN_020d49b4.c
/* Build and send an unreliable GT2 Ack packet for the connection's expected serial number. */
#include "psz_upper_v8.h"

s32 Gti2_SendAck(Gti2Connection *conn)
{
    u16 vdp_len;
    u8 pkt[8];
    s32 offset = 0;
    if (conn->socket->protocol_type == GTI2_PROTO_VDP) {
        vdp_len = GTI2_VDP_HDR_ACK;
        __memcpy(pkt, &vdp_len, 2);
        offset += 2;
    }
    __memcpy(pkt + offset, g_Gti2MagicBytes, GTI2_MAGIC_LEN);
    pkt[offset + 2] = GTI2_PKT_ACK;
    Gti2_WriteU16Be(pkt, offset + 3, conn->expected_serial);
    if (Gti2_SendDatagram(conn, pkt, offset + 5) == 0)
        return 0;
    conn->pending_ack = 0;
    return 1;
}
