// FUN_020a1e20 - readable. matched: src/arm9/FUN_020a1e20.c
/* Set all four coordinate and size words of a HUD rectangle structure. */
#include <psz_ui_v3.h>

void HudRect4_Set(HudRect4 *rect, u32 x, u32 y, u32 width, u32 height)
{
    rect->x = x;
    rect->y = y;
    rect->width = width;
    rect->height = height;
}
