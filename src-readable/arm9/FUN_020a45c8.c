// FUN_020a45c8 - readable. matched: src/arm9/FUN_020a45c8.c
/* Configure main-screen 2D BG1CNT register fields while preserving priority and mosaic bits. */
#include <psz_hud_sys.h>

void MainBg1_ConfigureControl(u32 screen_size, u32 color_mode, u32 screen_base, u32 char_base, u32 area_over)
{
    MainBg1_SetFields(MAIN_BG1CNT_PRESERVE_MASK,
                      screen_size << MAIN_BG1CNT_SIZE_SHIFT,
                      color_mode << MAIN_BG1CNT_COLOR_SHIFT,
                      screen_base << MAIN_BG1CNT_SCREEN_SHIFT,
                      char_base << MAIN_BG1CNT_CHAR_SHIFT,
                      area_over << MAIN_BG1CNT_WRAP_SHIFT);
}
