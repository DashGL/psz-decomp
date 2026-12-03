// FUN_020c85a0 - readable. matched: src/arm9/FUN_020c85a0.c
/* Prepend a 16-byte routing header and transmit a payload over a tracked GameSpy Core GT2 connection. */
#include "psz_upper_v7.h"

s32 GsCore_SendMessage(s32 remote_ip, u16 remote_port, s8 *header_tag, s32 payload_ptr, s32 payload_len, s32 reliable)
{
    GsCoreConnEntry lookup_key;
    s32 addr_str[6];
    GsCoreState *core = GsCore_GetContext();
    s32 total_len;
    GsCoreConnEntry *conn_entry;
    s32 conn_idx;
    if (!core->initialized)
        return GS_CORE_ERR_NOT_INIT;
    if (*header_tag)
        total_len = payload_len + GS_CORE_HEADER_BYTES;
    else
        total_len = payload_len;
    lookup_key.ip = remote_ip;
    lookup_key.port = remote_port;
    conn_idx = GsArray_Search(core->conn_array, &lookup_key, UPPER7_FN_TO_VOIDPTR(GsCore_CompareEndpoint), 0, 0);
    if (conn_idx == -1) {
        Gt2_AddrToString(remote_ip, remote_port, addr_str);
        return GS_CORE_ERR_NO_CONN;
    }
    conn_entry = GsArray_Nth(core->conn_array, conn_idx);
    if (total_len > Gt2_GetOutgoingBufSize(conn_entry->gt2_conn) && reliable)
        return GS_CORE_ERR_MSG_TOO_BIG;
    {
        void *send_buf = GsMem_Alloc(total_len);
        s32 send_err;
        UPPER7_COPY_B16(send_buf, header_tag);
        Upper7_MemCpy(UPPER7_TO_CHAR_PTR(send_buf) + GS_CORE_HEADER_BYTES, UPPER7_TO_VOIDPTR(payload_ptr), payload_len);
        send_err = Gt2_Send(conn_entry->gt2_conn, send_buf, total_len, reliable);
        GsMem_Free(send_buf);
        if (send_err)
            return GS_CORE_ERR_SEND_FAIL;
    }
    return GS_CORE_ERR_OK;
}
