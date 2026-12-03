// FUN_020d4104 - readable. matched: src/arm9/FUN_020d4104.c
/* Dispatch an unreliable GT2 control packet (ACK, NACK, PING, PONG, or CLOSED) to its handler. */
#include "psz_upper_v9.h"

s32 Gti2_HandleUnreliableMessage(Gti2Connection *conn, s32 pkt_type, const u8 *pkt, s32 pkt_len)
{
    s32 hdr_len = conn->socket->protocol_offset + GTI2_UNREL_HDR_OVERHEAD;
    s32 body_len = pkt_len - hdr_len;
    if (pkt_type == GTI2_PKT_ACK) {
        if (!Gti2_HandleAckPacket(conn, pkt + hdr_len, body_len))
            return 0;
    } else if (pkt_type == GTI2_PKT_NACK) {
        if (!Gti2_HandleNackPacket(conn, pkt + hdr_len, body_len))
            return 0;
    } else if (pkt_type == GTI2_PKT_PING) {
        if (!Gti2_HandlePingPacket(conn, pkt, pkt_len))
            return 0;
    } else if (pkt_type == GTI2_PKT_PONG) {
        if (!Gti2_HandlePongPacket(conn, pkt + hdr_len, body_len))
            return 0;
    } else if (pkt_type == GTI2_PKT_CLOSED) {
        if (!Gti2_HandleClosedPacket(conn, pkt_type, pkt, pkt_len))
            return 0;
    }
    return 1;
}
