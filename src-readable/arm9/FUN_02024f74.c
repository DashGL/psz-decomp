// FUN_02024f74 - readable. matched: src/arm9/FUN_02024f74.c
/* Pad a packet buffer with fill_byte up to min_len bytes and return the updated cursor. */
#include "psz_nns_arm_v3.h"

u8 *CPSi_PadPacketBuffer(u8 fill_byte, u32 min_len, u8 *cursor, u32 cur_len)
{
    if (cur_len < min_len) {
        u32 pad_len = min_len - cur_len;
        MI_CpuFill8(cursor, fill_byte, pad_len);
        cursor += pad_len;
    }
    return cursor;
}
