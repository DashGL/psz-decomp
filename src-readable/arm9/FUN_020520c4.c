// FUN_020520c4 - readable. matched: src/arm9/FUN_020520c4.c
/* Configure display VRAM preset F (full LCDC clear, LCDC banks A+B, sub BG/OBJ). */
#include <psz_game_v6.h>

void VramPreset_SetupModeF(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    Gx_SetBankForLCDC(511);
    G6_VRAM_CLEAR_FAST(G6_VRAM_LCDC_ADDR, G6_VRAM_LCDC_SIZE);
    Gx_ResetBankForLCDC();
    Gx_SetBankForLCDC(3);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBG(4);
    G6_SET_BG_PRIO(main_bg, 0, 3);
    G6_CLR_BG_PRIO(main_bg, 1);
    G6_SET_BG_PRIO(main_bg, 2, 1);
    G6_SET_BG_PRIO(main_bg, 3, 2);
    G6_CLR_BG_PRIO(sub_bg, 0);
    G6_SET_BG_PRIO(sub_bg, 1, 1);
    G6_SET_BG_PRIO(sub_bg, 2, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
}
