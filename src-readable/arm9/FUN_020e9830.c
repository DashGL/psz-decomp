// FUN_020e9830 - readable. matched: src/arm9/FUN_020e9830.c
/* Begin a reliable DWC transport transmission by sending its header and initial payload chunk over GT2. */
#include "psz_upper_v9.h"

s32 DwcXport_SendReliable(u16 msg_type, void *aid_conn, void *payload, s32 payload_len)
{
    u8 hdr_buf[DWC_XPORT_HDR_SIZE];
    DwcTransportSlot *slot = DwcXport_GetSlot(aid_conn);
    s32 chunk_len;
    s32 total_len;

    if (!DwcXport_CanSend(aid_conn, msg_type))
        return 0;
    slot->active = 1;
    slot->send_buf = payload;
    slot->sent_bytes = 0;
    slot->total_bytes = payload_len;
    DwcXport_BuildHeader(hdr_buf, msg_type, payload_len);
    DwcXport_SendGt2(aid_conn, hdr_buf, DWC_XPORT_HDR_SIZE, 1);
    chunk_len = g_DwcTransportGlobal->max_chunk_size;
    if (payload_len <= chunk_len)
        chunk_len = payload_len;
    if (chunk_len > DwcXport_GetSendFreeSpace(aid_conn))
        return 1;
    DwcXport_SendGt2(aid_conn, payload, chunk_len, 1);
    slot->sent_bytes += chunk_len;
    total_len = slot->total_bytes;
    if (slot->sent_bytes == total_len) {
        DwcTransportSendCb send_cb;
        slot->active = 0;
        slot->send_buf = 0;
        slot->sent_bytes = 0;
        slot->total_bytes = 0;
        send_cb = g_DwcTransportGlobal->send_cb;
        if (send_cb && msg_type == DWC_XPORT_TYPE_RELIABLE)
            send_cb(total_len, aid_conn);
    }
    return 1;
}
