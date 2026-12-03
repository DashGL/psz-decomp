// FUN_020d48fc - readable. matched: src/arm9/FUN_020d48fc.c
/* Send an unreliable GT2 message, escaping leading magic bytes through the scratch outgoing buffer. */
#include "psz_upper_v9.h"

s32 Gti2_SendUnreliableMessage(Gti2Connection *conn, const u8 *msg, s32 msg_len)
{
    s32 buf_len;
    u8 *buf_base;
    s32 escaped_len;
    if (msg_len < GTI2_MAGIC_LEN || Upper9_MemCmp(msg + conn->socket->protocol_offset, g_Gti2MagicBytes, GTI2_MAGIC_LEN)) {
        if (!Gti2_SendConnectionData(conn, msg, msg_len))
            return 0;
        return 1;
    }
    escaped_len = msg_len + GTI2_MAGIC_LEN;
    if (Gti2_BufferFreeSpace(&conn->outgoing_buf) < escaped_len)
        return 1;
    buf_base = conn->outgoing_buf.buf;
    buf_len = conn->outgoing_buf.len;
    if (conn->socket->protocol_type == GTI2_PROTO_VDP)
        Gti2_BufferWriteData(&conn->outgoing_buf, msg, GTI2_MAGIC_LEN);
    Gti2_BufferWriteData(&conn->outgoing_buf, g_Gti2MagicBytes, GTI2_MAGIC_LEN);
    Gti2_BufferWriteData(&conn->outgoing_buf, msg + conn->socket->protocol_offset, msg_len - conn->socket->protocol_offset);
    if (!Gti2_SendConnectionData(conn, buf_base + buf_len, escaped_len))
        return 0;
    Gti2_BufferShorten(&conn->outgoing_buf, -1, escaped_len);
    return 1;
}
