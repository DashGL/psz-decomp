// FUN_020da518 - readable. matched: src/arm9/FUN_020da518.c
/* Receive and decrypt incoming TCP data from the master server and dispatch list or push messages. */
#include "psz_upper_v9.h"

s32 Sb_ServerListThinkTcp(SbServerList *slist)
{
    s32 prev_len;
    s32 bytes_read;
    s32 status;
    if (!Gs_CanReceiveOnSocket(slist->slsocket))
        return 0;
    prev_len = slist->inbuffer_len;
    bytes_read = Gs_SockRecv(slist->slsocket, slist->inbuffer + prev_len, SB_INBUF_SIZE - prev_len, 0);
    if (UPPER9_TO_U32(bytes_read + 1) <= 1u) {
        Sb_ServerListOnDisconnect(slist);
        return SB_ERR_CONNECT;
    }
    status = 0;
    slist->inbuffer_len += bytes_read;
    if (slist->state == SB_LIST_STATE_CONNECTED || slist->crypt_initialized > 0)
        Goa_Decrypt(slist->crypt_key, slist->inbuffer + prev_len, slist->inbuffer_len - prev_len);
    if (slist->state == SB_LIST_STATE_READING)
        status = Sb_ProcessIncomingList(slist);
    if (status)
        return status;
    if (slist->state == SB_LIST_STATE_CONNECTED && slist->inbuffer_len > 0)
        return Sb_ProcessIncomingMessages(slist);
    return 0;
}
