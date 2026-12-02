// FUN_020b2090 - readable. matched: src/arm9/FUN_020b2090.c
/* Configure Sub 2D Engine BG3CNT size, color, screen base, and char base bits. */
#include <psz_shop_ui.h>

void SubBg3_ConfigureControl(u32 screen_size, u32 color_mode, u32 screen_base, u32 char_base)
{
    SubBg3_WriteControl((SubBg3_ReadControl() & BGCNT_PRESERVE_MASK) |
                        (screen_size << BGCNT_SIZE_SHIFT) |
                        (color_mode << BGCNT_COLOR_SHIFT) |
                        (screen_base << BGCNT_SCREEN_SHIFT) |
                        (char_base << BGCNT_CHAR_SHIFT));
}
