// FUN_020d9580 - readable. matched: src/arm9/FUN_020d9580.c
/* Transmit a buffer to the master server, reconnecting once if the initial send fails before any recv. */
#include "psz_upper_v8.h"

s32 Sb_SendMasterData(SbServerList *slist, const void *data, s32 len)
{
    s32 retries_left = 1;
    s32 sent;
    s32 conn_err;
    do {
        retries_left--;
        sent = Gs_Send(slist->master_sock, data, len, 0);
        if (sent > 0 || retries_left < 0 || slist->recv_len > 0)
            break;
        Sb_ServerListDisconnect(slist);
        conn_err = Sb_MasterConnect(slist, 0, 0, 2, 0);
        if (conn_err) {
            Sb_ServerListClear(slist);
            return conn_err;
        }
    } while (retries_left >= 0);
    if (sent <= 0)
        return SB_SEND_ERR_SOCKET;
    return 0;
}
