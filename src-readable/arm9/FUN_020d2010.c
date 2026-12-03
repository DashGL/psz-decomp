// FUN_020d2010 - readable. matched: src/arm9/FUN_020d2010.c
/* Poll the GStats socket, grow the receive buffer as needed, and dispatch complete incoming messages. */
#include "psz_upper_v9.h"

#pragma opt_common_subs off
s32 Gstats_Think(void)
{
    if (g_GstatsSockState.sock == GSTATS_SOCK_INVALID)
        return 0;
    if (g_GstatsState.conn_state != GSTATS_STATE_CONNECTED)
        return 0;
    while (Gstats_CanReceive(g_GstatsSockState.sock)) {
        s32 bytes_read;
        s32 consumed;
        s32 cur_len;
        if (g_GstatsState.recv_cap - g_GstatsState.recv_len < GSTATS_RECV_MIN_FREE) {
            if (g_GstatsState.recv_cap < GSTATS_RECV_INIT_CAP)
                g_GstatsState.recv_cap = GSTATS_RECV_INIT_CAP;
            else
                g_GstatsState.recv_cap = g_GstatsState.recv_cap << 1;
            g_GstatsState.recv_buf = Gs_Realloc(g_GstatsState.recv_buf, g_GstatsState.recv_cap + 1);
            if (!g_GstatsState.recv_buf)
                return 0;
        }
        cur_len = g_GstatsState.recv_len;
        bytes_read = Gs_SockRecv(UPPER9_GSTATS_VOL_SOCK(), g_GstatsState.recv_buf + cur_len, g_GstatsState.recv_cap - cur_len, 0);
        if (bytes_read <= 0) {
            Gstats_Disconnect();
            return 0;
        }
        g_GstatsState.recv_len += bytes_read;
        g_GstatsState.recv_buf[g_GstatsState.recv_len] = 0;
        consumed = Gstats_ProcessBuffer(g_GstatsState.recv_buf, g_GstatsState.recv_len);
        if (consumed == g_GstatsState.recv_len)
            g_GstatsState.recv_len = 0;
        else {
            Upper9_MemMove(g_GstatsState.recv_buf, g_GstatsState.recv_buf + consumed, g_GstatsState.recv_len - consumed);
            g_GstatsState.recv_len -= consumed;
        }
    }
    if (g_GstatsSockState.sock == GSTATS_SOCK_INVALID)
        return 0;
    return 1;
}
