// FUN_020da200 - readable. matched: src/arm9/FUN_020da200.c
/* Parse a map-loop response message for an existing server and invoke maploop_cb with the map list. */
#include "psz_upper_v9.h"

s32 Sb_ProcessMapLoop(SbServerList *slist, const u8 *buf, s32 remaining)
{
    const u8 *map_names[SB_MAPLOOP_MAX_KEYS];

    if (remaining < 11)
        return SB_ERR_PARSE;
    {
        u32 change_time;
        u32 ip;
        u16 port;
        __memcpy(&ip, buf, 4);
        __memcpy(&port, buf + 4, 2);
        {
            s32 srv_idx = Sb_ServerListFindByIpPort(slist, ip, port);
            SbServer *server;
            s32 num_maps;
            s32 idx;
            if (srv_idx == -1)
                return 0;
            server = Sb_ServerListNth(slist, srv_idx);
            __memcpy(&change_time, buf + 6, 4);
            remaining -= 11;
            change_time = UPPER9_BSWAP32_BYTE(change_time);
            num_maps = buf[10];
            buf += 11;
            for (idx = 0; idx < num_maps && idx < SB_MAPLOOP_MAX_KEYS; idx++) {
                s32 str_len;
                if (remaining < 1)
                    break;
                str_len = Sb_NullTermStrLen(buf, remaining);
                if (str_len == -1)
                    return SB_ERR_PARSE;
                map_names[idx] = buf;
                buf += str_len;
                remaining -= str_len;
            }
            if (!slist->maploop_cb)
                return 0;
            slist->maploop_cb(slist, server, change_time, idx, map_names, slist->instance);
        }
    }
    return 0;
}
