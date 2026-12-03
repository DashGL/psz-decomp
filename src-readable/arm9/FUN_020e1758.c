// FUN_020e1758 - readable. matched: src/arm9/FUN_020e1758.c
/* Build a 32-bit AID bitmask from an array of AID byte values. */
#include "psz_upper_v4.h"

u32 DwcConn_BuildAidBitmap(const u8 *aid_list, s32 count)
{
    u32 bitmap = 0;
    s32 index;
    for (index = 0; index < count; index++)
        bitmap |= 1 << aid_list[index];
    return bitmap;
}
