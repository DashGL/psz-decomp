// FUN_020c5138 - readable. matched: src/arm9/FUN_020c5138.c
/* Return 1 if header begins with the 4-byte "ZPR\0" compressed archive magic, else 0. */
#include <psz_engine_ext.h>

s32 Zpr_HasMagicHeader(const u8 *header)
{
    if (header[0] == ZPR_MAGIC_0 && header[1] == ZPR_MAGIC_1
        && header[2] == ZPR_MAGIC_2 && header[3] == ZPR_MAGIC_3)
        return 1;
    return 0;
}
