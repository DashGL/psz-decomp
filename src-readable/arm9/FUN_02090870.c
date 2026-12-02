// FUN_02090870 - readable. matched: src/arm9/FUN_02090870.c
/* Configure size, color mode, screen base, and char base in the Sub-engine BG3CNT register. */
#include <psz_msg_ui.h>

void SubDisplay_ConfigBg3(u32 bg_size, u32 color_mode, u32 screen_base, u32 char_base)
{
    vu16 *bg3_reg = REG_DB_BG3CNT_PTR;

    *bg3_reg = (*bg3_reg & SUB_BG3CNT_PRESERVE_MASK) |
               (bg_size << SUB_BG3CNT_SIZE_SHIFT) |
               (color_mode << SUB_BG3CNT_COLOR_SHIFT) |
               (screen_base << SUB_BG3CNT_SCREEN_SHIFT) |
               (char_base << SUB_BG3CNT_CHAR_SHIFT);
}
