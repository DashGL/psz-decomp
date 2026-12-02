// FUN_020af4a4 - readable. matched: src/arm9/FUN_020af4a4.c
/* Configure Main 2D Engine BG1CNT size, color, screen base, char base, and wrap bits. */
#include <psz_shop_ui.h>

void MainBg1_ConfigureControl(u32 screen_size, u32 color_mode, u32 screen_base,
                              u32 char_base, u32 wrap_flag)
{
    MainBg1_WriteControl((MainBg1_ReadControl() & BGCNT_PRESERVE_MASK) |
                         (screen_size << BGCNT_SIZE_SHIFT) |
                         (color_mode << BGCNT_COLOR_SHIFT) |
                         (screen_base << BGCNT_SCREEN_SHIFT) |
                         (char_base << BGCNT_CHAR_SHIFT) |
                         (wrap_flag << BGCNT_WRAP_SHIFT));
}
