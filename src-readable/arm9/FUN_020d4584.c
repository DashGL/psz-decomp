// FUN_020d4584 - readable. matched: src/arm9/FUN_020d4584.c
/* Reserve send-buffer space and write the framing header for a new outgoing reliable GT2 message. */
#include "psz_upper_v9.h"

s32 Gti2_BeginReliableMessage(Gti2Connection *conn, s32 msg_type, s32 total_len, s32 *overflow_out)
{
    u16 vdp_len = UPPER9_TO_U16(total_len - conn->socket->protocol_offset);
    if (Gti2_BufferFreeSpace(&conn->outgoing_buf) < total_len) {
        if (!Gti2_HandleBufferOverflow(conn))
            return 0;
        *overflow_out = 1;
        return 1;
    }
    if (!Gti2_AddOutgoingMessage(conn, conn->next_send_seq, total_len)) {
        if (!Gti2_HandleBufferOverflow(conn))
            return 0;
        *overflow_out = 1;
        return 1;
    }
    if (conn->socket->protocol_type == GTI2_PROTO_VDP)
        Gti2_BufferWriteData(&conn->outgoing_buf, &vdp_len, conn->socket->protocol_offset);
    Gti2_BufferWriteData(&conn->outgoing_buf, g_Gti2MagicBytes, GTI2_MAGIC_LEN);
    Gti2_BufferWriteByte(&conn->outgoing_buf, UPPER9_TO_U8(msg_type));
    Gti2_BufferWriteU16(&conn->outgoing_buf, conn->next_send_seq++);
    Gti2_BufferWriteU16(&conn->outgoing_buf, conn->expected_recv_seq);
    *overflow_out = 0;
    return 1;
}
