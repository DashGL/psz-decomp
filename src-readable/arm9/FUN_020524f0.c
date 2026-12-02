// FUN_020524f0 - readable. matched: src/arm9/FUN_020524f0.c
/* Configure display VRAM preset M (direct LCDC clear and minimal main/sub BG banks). */
#include <psz_game_v6.h>

void VramPreset_SetupModeM(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Gx_SetBankForLCDC(511);
    G6_VRAM_CLEAR_FAST(G6_VRAM_LCDC_ADDR, G6_VRAM_LCDC_SIZE);
    Gx_ResetBankForLCDC();
    Gx_SetBankForBG(48);
    Gx_SetBankForSubBG(4);
    G6_CLR_BG_PRIO(main_bg, 0);
    G6_CLR_BG_PRIO(main_bg, 1);
    G6_SET_BG_PRIO(main_bg, 2, 1);
    G6_SET_BG_PRIO(main_bg, 3, 3);
    G6_SET_BG_PRIO(sub_bg, 0, 2);
    G6_SET_BG_PRIO(sub_bg, 1, 1);
    G6_CLR_BG_PRIO(sub_bg, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
}
