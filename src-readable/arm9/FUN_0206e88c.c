// FUN_0206e88c - readable. matched: src/arm9/FUN_0206e88c.c
/* Copy eight signed-byte level parameter entries from src to dst in forward order. */
#include <psz_field_ai.h>

void LevelParam_Copy8(s8 *dst, const s8 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
}
