// FUN_020bc244 - readable. matched: src/arm9/FUN_020bc244.c
/* Write stylus (x, y) coordinates when newly released and return the released flag. */
#include <psz_engine.h>

u32 Touch_GetReleasedPos(u16 *out_x, u16 *out_y)
{
    if (g_TouchState_DAT.released) {
        *out_x = g_TouchState_DAT.x;
        *out_y = g_TouchState_DAT.y;
    }
    return g_TouchState_DAT.released;
}
