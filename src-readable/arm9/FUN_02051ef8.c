// FUN_02051ef8 - readable. matched: src/arm9/FUN_02051ef8.c
/* Configure display VRAM preset C (full LCDC clear, tex/OBJ banks, main BG prio 3/0/1/2). */
#include <psz_game_v6.h>

void VramPreset_SetupModeC(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    Gx_SetBankForLCDC(511);
    G6_VRAM_CLEAR_FAST(G6_VRAM_LCDC_ADDR, G6_VRAM_LCDC_SIZE);
    Gx_ResetBankForLCDC();
    Gx_SetBankForTex(3);
    Gx_SetBankForTexPltt(16);
    Gx_SetBankForOBJ(96);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBG(4);
    Gx_SetBankForSubBGExtPltt(128);
    G6_SET_BG_PRIO(main_bg, 0, 3);
    G6_CLR_BG_PRIO(main_bg, 1);
    G6_SET_BG_PRIO(main_bg, 2, 1);
    G6_SET_BG_PRIO(main_bg, 3, 2);
    G6_SET_BG_PRIO(sub_bg, 0, 2);
    G6_SET_BG_PRIO(sub_bg, 1, 1);
    G6_CLR_BG_PRIO(sub_bg, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
}
