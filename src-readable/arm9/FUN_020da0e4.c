// FUN_020da0e4 - readable. matched: src/arm9/FUN_020da0e4.c
/* Parse a player-search response message from the master server and invoke playersearch_cb per match. */
#include "psz_upper_v9.h"

s32 Sb_ProcessPlayerSearch(SbServerList *slist, const u8 *buf, s32 remaining)
{
    s32 is_final;
    s32 idx;
    s32 match_count;

    if (remaining < 2)
        return SB_ERR_PARSE;
    is_final = buf[0];
    remaining -= 2;
    match_count = buf[1];
    buf += 2;
    {
        u32 ip;
        u32 last_seen;
        u16 port;
        for (idx = 0; idx < match_count; idx++) {
            const u8 *nick = buf;
            s32 str_len = Sb_NullTermStrLen(buf, remaining);
            if (str_len == -1)
                return SB_ERR_PARSE;
            remaining -= str_len;
            buf += str_len;
            if (remaining < 11)
                return SB_ERR_PARSE;
            remaining -= 10;
            __memcpy(&ip, buf, 4);
            __memcpy(&port, buf + 4, 2);
            __memcpy(&last_seen, buf + 6, 4);
            buf += 10;
            last_seen = UPPER9_BSWAP32_BYTE(last_seen);
            str_len = Sb_NullTermStrLen(buf, remaining);
            if (str_len == -1)
                return SB_ERR_PARSE;
            slist->playersearch_cb(slist, nick, ip, port, last_seen, buf, slist->instance);
            buf += str_len;
            remaining -= str_len;
        }
    }
    if (is_final)
        slist->playersearch_cb(slist, 0, 0, 0, 0, 0, slist->instance);
    return 0;
}
