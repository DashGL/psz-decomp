// FUN_020523c4 - readable. matched: src/arm9/FUN_020523c4.c
/* Configure display VRAM preset K (full LCDC clear, tex + OBJ ext palette, main prio 1/2/3/0). */
#include <psz_game_v6.h>

void VramPreset_SetupModeK(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    Gx_SetBankForLCDC(511);
    G6_VRAM_CLEAR_FAST(G6_VRAM_LCDC_ADDR, G6_VRAM_LCDC_SIZE);
    Gx_ResetBankForLCDC();
    Gx_SetBankForTex(3);
    Gx_SetBankForTexPltt(96);
    Gx_SetBankForOBJExtPltt(16);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBG(4);
    G6_SET_BG_PRIO(main_bg, 0, 1);
    G6_SET_BG_PRIO(main_bg, 1, 2);
    G6_SET_BG_PRIO(main_bg, 2, 3);
    G6_CLR_BG_PRIO(main_bg, 3);
    G6_SET_BG_PRIO(sub_bg, 0, 3);
    G6_SET_BG_PRIO(sub_bg, 1, 2);
    G6_SET_BG_PRIO(sub_bg, 2, 1);
    G6_CLR_BG_PRIO(sub_bg, 3);
}
