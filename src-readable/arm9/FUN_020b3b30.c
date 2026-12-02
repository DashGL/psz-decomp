// FUN_020b3b30 - readable. matched: src/arm9/FUN_020b3b30.c
/* Subtract a 3-component unsigned vector from a destination vector componentwise. */
#include <psz_ui_v3.h>

void Vec3U32_SubAssign(UiV3_Vec3U32 *dst, const UiV3_Vec3U32 *src)
{
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}
