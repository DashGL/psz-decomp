// FUN_020d9840 - readable. matched: src/arm9/FUN_020d9840.c
/* Disconnect an SbServerList from the master server, releasing buffers and resetting parse state. */
#include "psz_upper_v8.h"

void Sb_ServerListDisconnect(SbServerList *slist)
{
    if (slist->recv_buf)
        Gs_Free(slist->recv_buf);
    slist->recv_buf = 0;
    slist->recv_len = 0;
    if (slist->master_sock != -1)
        Gs_SocketClose(slist->master_sock);
    slist->master_sock = -1;
    slist->state = SB_SLIST_STATE_DISCONNECTED;
    Sb_ClearPopularValues(slist);
    slist->expected_elements = -1;
    Sb_ClearKeyList(slist);
}
