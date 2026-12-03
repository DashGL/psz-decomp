// FUN_020d8494 - readable. matched: src/arm9/FUN_020d8494.c
/* Parse one fragment of a QR2 splitnum response packet, updating the received-fragment bitmask and server key table. */
#include "psz_arm9_final_d.h"

void FdSb_ParseSplitKeyPacket(FdSbServer *server, const char *buf, int len)
{
    int str_len, section_kind, row_idx;
    const char *key, *val;
    char indexed_key[0x80];
    int is_last = 0;

    if (!*buf)
        return;
    str_len = FdSb_NextNullStrLen(buf, len);
    if (str_len < 0)
        return;
    key = buf;
    buf += str_len;
    len -= str_len;
    if (FdCrt_StrNICmp(FdSb_SplitHeaderPrefixDat, key, FdCrt_StrLen(FdSb_SplitHeaderPrefixDat)))
        return;
    if (len < 1)
        return;
    {
        u32 seq_byte = FD_AS_U8(*buf++);
        len--;
        if ((seq_byte & 0x80) == 0x80) {
            is_last = 1;
            seq_byte ^= 0x80;
        }
        if (seq_byte > 7)
            return;
        if (is_last == 1)
            server->split_state |= FD_AS_S8(0xff << seq_byte);
        else
            server->split_state |= (1 << seq_byte);
    }
    if (len < 1)
        return;
    while (len > 0) {
        section_kind = *buf++;
        len--;
        if (section_kind < 0 || section_kind > 2)
            return;
        while (*buf) {
            str_len = FdSb_NextNullStrLen(buf, len);
            if (str_len < 0)
                return;
            key = buf;
            buf += str_len;
            len -= str_len;
            if (section_kind == 0) {
                str_len = FdSb_NextNullStrLen(buf, len);
                if (str_len < 0)
                    return;
                val = buf;
                buf += str_len;
                len -= str_len;
                if (!FdSb_IsKeyHidden(key))
                    FdSb_ServerAddKeyVal(server, key, val);
            } else {
                if (len < 1)
                    return;
                row_idx = *buf;
                buf++;
                len--;
                while (*buf) {
                    str_len = FdSb_NextNullStrLen(buf, len);
                    if (str_len < 0)
                        return;
                    val = buf;
                    buf += str_len;
                    len -= str_len;
                    FdCrt_Sprintf(indexed_key, FdSb_IndexedKeyFmtDat, key, row_idx);
                    FdSb_ServerAddKeyVal(server, indexed_key, val);
                    row_idx++;
                }
                if (len > 0) {
                    buf++;
                    len--;
                }
            }
        }
        if (len > 0) {
            if (*buf)
                return;
            buf++;
            len--;
        }
    }
}
