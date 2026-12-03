// FUN_020d8b0c - readable. matched: src/arm9/FUN_020d8b0c.c
/* Return the aggregate ServerBrowser state derived from pending queries and server-list status. */
#include "psz_upper_v3.h"

s32 ServerBrowser_State(const ServerBrowser *browser)
{
    s32 list_state;
    if (browser->query_engine.pending_list.count > 0)
        return SB_STATE_QUERYING;
    list_state = browser->server_list.state;
    if (list_state == SB_LIST_STATE_DISCONNECTED || list_state == SB_LIST_STATE_IDLE)
        return SB_STATE_LIST_TRANSFERRING;
    if (list_state == SB_LIST_STATE_TRANSFERRING)
        return SB_STATE_CONNECTED;
    return SB_STATE_ERROR;
}
