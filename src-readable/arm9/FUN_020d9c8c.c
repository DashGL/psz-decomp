// FUN_020d9c8c - readable. matched: src/arm9/FUN_020d9c8c.c
/* Parse one server entry from a master-server stream buffer, allocate its SbServer, and append it. */
#include "psz_upper_v9.h"

s32 Sb_ParseServer(SbServerList *slist, const u8 *buf, s32 buf_len)
{
    s32 hdr_len;
    u16 port;
    u32 ip;
    u8 flags = 0;
    SbServer *server;
    s32 consumed;
    if (buf_len < 1)
        return 0;
    flags = buf[0];
    hdr_len = Sb_ServerHeaderLen(flags);
    if (buf_len < hdr_len)
        return 0;
    if (flags & SB_SERVER_FLAG_HAS_KEYS) {
        if (!Sb_AllKeysPresent(slist, buf + hdr_len, buf_len - hdr_len))
            return 0;
    }
    if (flags & SB_SERVER_FLAG_HAS_FULL_KEYS) {
        if (!Sb_FullKeysPresent(buf + hdr_len, buf_len - hdr_len))
            return 0;
    }
    if (!Upper9_MemCmp(buf + 1, g_SbEndOfListMarker, 4))
        return -1;
    Sb_ParseServerIpPort(slist, buf, buf_len, &ip, &port);
    server = Sb_ServerAlloc(slist, ip, port);
    if (Sb_ServerIsNull(server))
        return -2;
    consumed = Sb_ParseServerKeys(slist, server, buf, buf_len, 1);
    Sb_ServerListAppendServer(slist, server);
    return consumed;
}
