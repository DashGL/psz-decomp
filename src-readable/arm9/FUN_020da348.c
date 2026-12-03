// FUN_020da348 - readable. matched: src/arm9/FUN_020da348.c
/* Parse a master-server push-server message, inserting or updating the server record and notifying list_cb. */
#include "psz_upper_v9.h"

s32 Sb_ProcessPushServer(SbServerList *slist, const u8 *buf, s32 buf_len)
{
    u32 ip;
    u16 port;
    SbServer *server = 0;
    s32 existing_idx;

    if (buf_len < 5)
        return SB_ERR_PARSE;
    Sb_ParseServerIpPort(slist, buf, buf_len, &ip, &port);
    existing_idx = Sb_ServerListFindByIpPort(slist, ip, port);
    if (existing_idx == -1) {
        server = Sb_ServerAlloc(slist, ip, port);
        if (Sb_ServerIsNull(server))
            return SB_ERR_ALLOC;
    } else
        server = Sb_ServerListNth(slist, existing_idx);
    if (Sb_ParseServerKeys(slist, server, buf, buf_len, 0) < 0)
        return SB_ERR_PARSE;
    if (existing_idx == -1)
        Sb_ServerListAppendServer(slist, server);
    slist->list_cb(slist, SB_LIST_CB_SERVER_ADDED, server, slist->instance);
    return 0;
}
