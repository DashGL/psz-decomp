// FUN_020d9280 - readable. matched: src/arm9/FUN_020d9280.c
/* Handle master-server disconnection, extracting any leading error message before notifying and closing. */
#include "psz_upper_v9.h"

void Sb_ServerListOnDisconnect(SbServerList *slist)
{
    s32 buf_len = slist->inbuffer_len;
    if (buf_len > 0) {
        char *err_tag = g_SbReleaseStrPtr;
        if (UPPER9_TO_U32(buf_len) > UPPER9_TO_U32(Upper9_StrLen(err_tag))) {
            char *buf = slist->inbuffer;
            char *err_prefix = g_SbReleaseStrPtr;
            if (!Upper9_StrNCmp(buf, err_prefix, Upper9_StrLen(err_prefix))) {
                Sb_ServerListSetError(slist, buf + Upper9_StrLen(err_tag));
                slist->list_cb(slist, SB_LIST_CB_SERVER_ERROR, g_SbNullServer, slist->instance);
            }
        }
    }
    slist->list_cb(slist, SB_LIST_CB_QUERY_ERROR, g_SbNullServer, slist->instance);
    Sb_ServerListDisconnect(slist);
}
