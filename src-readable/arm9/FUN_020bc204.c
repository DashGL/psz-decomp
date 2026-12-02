// FUN_020bc204 - readable. matched: src/arm9/FUN_020bc204.c
/* Write stylus (x, y) coordinates when newly touched and return the triggered flag. */
#include <psz_engine.h>

u32 Touch_GetTriggeredPos(u16 *out_x, u16 *out_y)
{
    if (g_TouchState_DAT.triggered) {
        *out_x = g_TouchState_DAT.x;
        *out_y = g_TouchState_DAT.y;
    }
    return g_TouchState_DAT.triggered;
}
