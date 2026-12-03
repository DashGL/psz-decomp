// FUN_02024578 - readable. matched: src/arm9/FUN_02024578.c
/* Transmit a two-part TCP payload (header then optional body) sequentially. */
#include "psz_nns_arm_v3.h"

s32 CPSi_TcpSendTwoPart(s32 hdr_buf, s32 hdr_len, s32 body_buf, s32 body_len, s32 flags, s32 timeout)
{
    s32 sent = CPSi_TcpSendChunk(hdr_buf, hdr_len, flags, timeout);

    if (sent && body_len)
        return CPSi_TcpSendChunk(body_buf, body_len, flags, 0);
    return sent;
}
