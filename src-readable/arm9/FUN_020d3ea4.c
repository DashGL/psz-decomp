// FUN_020d3ea4 - readable. matched: src/arm9/FUN_020d3ea4.c
/* Parse a reliable GT2 packet header, retire acknowledged sends, and dispatch or queue by sequence. */
#include "psz_upper_v9.h"

s32 Gti2_HandleIncomingReliable(Gti2Connection *conn, s32 msg_type, u8 *pkt, s32 pkt_len)
{
    s32 proto_off = conn->socket->protocol_offset;
    s32 total_hdr = proto_off + GTI2_REL_HDR_OVERHEAD;
    s32 recv_seq;
    s32 ack_seq;
    s32 overflow;

    if (pkt_len < total_hdr)
        return UPPER9_BOOL_SELECT(Gti2_HandleUnrecognizedMsg(conn));
    recv_seq = Gti2_ReadU16BE(pkt + proto_off, GTI2_SEQ_FIELD_OFF);
    ack_seq = Gti2_ReadU16BE(pkt + conn->socket->protocol_offset, GTI2_ACK_FIELD_OFF);
    if (conn->socket->protocol_type == GTI2_PROTO_VDP && msg_type == GTI2_MSG_APP_RELIABLE) {
        pkt[conn->socket->protocol_offset + GTI2_ACK_FIELD_OFF] = pkt[0];
        pkt[conn->socket->protocol_offset + GTI2_ACK_FIELD_OFF + 1] = pkt[1];
        {
            s32 trim = total_hdr - conn->socket->protocol_offset;
            pkt += trim;
            pkt_len -= trim;
        }
    } else {
        pkt += total_hdr;
        pkt_len -= total_hdr;
    }
    if (!Gti2_HandleAck(conn, ack_seq))
        return 0;
    if (recv_seq == conn->expected_recv_seq) {
        Gti2_ScheduleAck(conn);
        if (!Gti2_HandleReliableMessage(conn, msg_type, pkt, pkt_len))
            return 0;
        return UPPER9_BOOL_SELECT(Gti2_CheckIncomingMessages(conn));
    }
    if (Gti2_SeqCompare(recv_seq, conn->expected_recv_seq) < 0) {
        Gti2_ScheduleAck(conn);
        return 1;
    }
    if (!Gti2_AddIncomingMessage(conn, msg_type, recv_seq, pkt, pkt_len, &overflow))
        return 0;
    if (overflow && !Gti2_HandleBufferOverflow(conn))
        return 0;
    return 1;
}
