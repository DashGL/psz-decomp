// FUN_020d20e0 - readable. matched: src/arm9/FUN_020d20e0.c
/* XOR-encode a GStats payload buffer in place using the repeating secret key. */
#include "psz_upper_v5.h"

void Gstats_XorEncode(s8 *data, s32 length)
{
    s8 *key_cursor = g_GstatsXorKey;
    s32 byte_idx;
    for (byte_idx = 0; byte_idx < length; byte_idx++) {
        data[byte_idx] ^= *key_cursor++;
        if (!*key_cursor)
            key_cursor = g_GstatsXorKey;
    }
}
