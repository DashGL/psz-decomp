// FUN_020bc26c - readable. matched: src/arm9/FUN_020bc26c.c
/* Write stylus (x, y) coordinates while held down and return the held flag. */
#include <psz_engine.h>

u32 Touch_GetHeldPos(u16 *out_x, u16 *out_y)
{
    if (g_TouchState_DAT.held) {
        *out_x = g_TouchState_DAT.x;
        *out_y = g_TouchState_DAT.y;
    }
    return g_TouchState_DAT.held;
}
