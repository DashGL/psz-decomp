// FUN_020d7090 - readable. matched: src/arm9/FUN_020d7090.c
/* Check whether a query key was seen recently, recording unseen keys in a 10-slot ring buffer. */
#include "psz_upper_v8.h"

s32 Qr2_CheckRecentKey(Qr2Rec *rec, s32 query_key)
{
    s32 slot = 0;
    char *cursor = UPPER8_QR2_REC_BYTE_PTR(rec);
    for (; slot < QR2_RECENT_KEY_COUNT; slot++, cursor += 4) {
        if (query_key == UPPER8_QR2_DEREF_KEY216(cursor))
            return 1;
    }
    rec->recent_key_idx = (rec->recent_key_idx + 1) % QR2_RECENT_KEY_COUNT;
    rec->recent_keys[rec->recent_key_idx] = query_key;
    return 0;
}
