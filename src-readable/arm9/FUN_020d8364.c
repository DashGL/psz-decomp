// FUN_020d8364 - readable. matched: src/arm9/FUN_020d8364.c
/* Parse a non-split QR2 full rules/players/teams response packet into a ServerBrowsing server's key-value table. */
#include "psz_arm9_final_d.h"

void FdSb_ParseFullKeyPacket(FdSbServer *server, const char *buf, int len)
{
    const char *key, *val, *key_list;
    int str_len, num_keys, pass, row_idx, key_idx;
    u16 row_count;
    char indexed_key[0x80];

    while (*buf) {
        str_len = FdSb_NextNullStrLen(buf, len);
        if (str_len < 0)
            return;
        key = buf;
        len -= str_len;
        buf += str_len;
        str_len = FdSb_NextNullStrLen(buf, len);
        if (str_len < 0)
            return;
        val = buf;
        buf += str_len;
        len -= str_len;
        if (!FdSb_IsKeyHidden(key))
            FdSb_ServerAddKeyVal(server, key, val);
    }
    buf++;
    len--;
    for (pass = 0; pass < 2; pass++) {
        if (len < 2)
            return;
        len -= 2;
        FD_READ_UNALIGNED_U16(row_count, buf);
        buf += 2;
        key_list = buf;
        row_count = FD_NTOHS_S32(row_count);
        num_keys = 0;
        while (*buf) {
            str_len = FdSb_NextNullStrLen(buf, len);
            if (str_len < 0 || str_len > 100)
                return;
            buf += str_len;
            num_keys++;
            len -= str_len;
        }
        buf++;
        len--;
        for (row_idx = 0; row_idx < row_count; row_idx++) {
            const char *cur_key = key_list;
            for (key_idx = 0; key_idx < num_keys; key_idx++) {
                str_len = FdSb_NextNullStrLen(buf, len);
                if (str_len < 0)
                    return;
                FdCrt_Sprintf(indexed_key, FdSb_IndexedKeyFmtDat, cur_key, row_idx);
                FdSb_ServerAddKeyVal(server, indexed_key, buf);
                buf += str_len;
                len -= str_len;
                cur_key += FdCrt_StrLen(cur_key) + 1;
            }
        }
    }
}
