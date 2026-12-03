// FUN_020c7d98 - readable. matched: src/arm9/FUN_020c7d98.c
/* Poll the GameSpy availability UDP probe, handle retry/timeout, and return current check status. */
#include "psz_upper_v7.h"

s32 GsAvail_ThinkCheck(void)
{
    u8 reply_buf[0x40];
    u8 src_addr[8];
    s32 addr_len = 8;
    u32 reply_status;

    if (g_GsAvailCheckState.socket == -1) {
        g_GsAvailCheckState.status = GS_AVAIL_STATUS_AVAILABLE;
        return GS_AVAIL_STATUS_AVAILABLE;
    }
    if (GsSocket_CanReceive(g_GsAvailCheckState.socket)) {
        s32 recv_len = GsSocket_RecvFrom(g_GsAvailCheckState.socket, reply_buf, sizeof(reply_buf), 0, src_addr, &addr_len);
        if (GsAvail_ParseReply(UPPER7_TO_CHAR_PTR(reply_buf), recv_len, UPPER7_TO_VOIDPTR(src_addr), &reply_status) == 0) {
            GsSocket_Close(g_GsAvailCheckState.socket);
            if (reply_status & 1)
                g_GsAvailCheckState.status = GS_AVAIL_STATUS_UNAVAILABLE;
            else if (reply_status & 2)
                g_GsAvailCheckState.status = GS_AVAIL_STATUS_TEMP_UNAVAIL;
            else
                g_GsAvailCheckState.status = GS_AVAIL_STATUS_AVAILABLE;
            return g_GsAvailCheckState.status;
        }
    }
    if (GsTime_GetCurrentMs() > g_GsAvailCheckState.last_send_time + GS_AVAIL_TIMEOUT_MS) {
        if (g_GsAvailCheckState.retry_count == 1) {
            GsSocket_Close(g_GsAvailCheckState.socket);
            g_GsAvailCheckState.status = GS_AVAIL_STATUS_AVAILABLE;
            return GS_AVAIL_STATUS_AVAILABLE;
        }
        GsAvail_SendCheckPacket();
        g_GsAvailCheckState.retry_count++;
    }
    return GS_AVAIL_STATUS_WAITING;
}
