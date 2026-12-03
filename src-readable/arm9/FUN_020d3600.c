// FUN_020d3600 - readable. matched: src/arm9/FUN_020d3600.c
/* Send a message over a connected GT2 link, validating VDP length and routing through send filters. */
#include "psz_upper_v9.h"

s32 Gti2_Send(Gti2Connection *conn, const void *msg, s32 msg_len, s32 reliable)
{
    u16 vdp_len;
    if (conn->state != GTI2_STATE_CONNECTED)
        return GTI2_RESULT_NOT_CONNECTED;
    Gti2_MessageCheck(&msg, &msg_len);
    if (reliable && conn->socket->protocol_type == GTI2_PROTO_VDP) {
        UPPER9_COPY_U16_BYTES(&vdp_len, msg);
        if (msg_len != vdp_len + conn->socket->protocol_offset)
            Upper9_AssertFail(g_Gti2AssertVdpLenExpr, g_Gti2MainFileStr, g_Gti2SendFuncStr, GTI2_ASSERT_VDP_LEN_LINE);
        if (msg_len != vdp_len + conn->socket->protocol_offset)
            return GTI2_RESULT_INVALID_MSG;
    }
    if (Gs_ArrayLength(conn->send_filters)) {
        Gti2_SendFilterCallback(conn, 0, msg, msg_len, reliable);
        return 0;
    }
    if (Gti2_SendMessage(conn, msg, msg_len, reliable))
        return 0;
    return GTI2_RESULT_SEND_FAILED;
}
