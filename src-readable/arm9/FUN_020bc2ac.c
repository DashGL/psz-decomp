// FUN_020bc2ac - readable. matched: src/arm9/FUN_020bc2ac.c
/* Return 1 if the current global touch coordinates lie strictly inside bounds. */
#include <psz_engine_v2.h>

s32 InputTouch_IsInsideRect(const TouchRect *bounds)
{
    s32 touch_x = g_TouchState[0].x;
    s32 touch_y = g_TouchState[0].y;

    if (touch_x > bounds->x && touch_x < bounds->x + bounds->width &&
        touch_y > bounds->y && touch_y < bounds->y + bounds->height)
        return 1;
    return 0;
}
