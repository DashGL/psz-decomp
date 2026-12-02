// FUN_0205214c - readable. matched: src/arm9/FUN_0205214c.c
/* Configure display VRAM preset G (full LCDC clear, 3-bank tex + OBJ ext palette). */
#include <psz_game_v6.h>

void VramPreset_SetupModeG(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    Gx_SetBankForLCDC(511);
    G6_VRAM_CLEAR_FAST(G6_VRAM_LCDC_ADDR, G6_VRAM_LCDC_SIZE);
    Gx_ResetBankForLCDC();
    Gx_SetBankForTex(7);
    Gx_SetBankForTexPltt(96);
    Gx_SetBankForBG(8);
    Gx_SetBankForOBJExtPltt(16);
    Gx_SetBankForSubBG(128);
    Gx_SetBankForSubOBJ(256);
    G6_SET_BG_PRIO(main_bg, 0, 1);
    G6_SET_BG_PRIO(main_bg, 1, 2);
    G6_SET_BG_PRIO(main_bg, 2, 3);
    G6_CLR_BG_PRIO(main_bg, 3);
    G6_SET_BG_PRIO(sub_bg, 0, 3);
    G6_SET_BG_PRIO(sub_bg, 1, 2);
    G6_SET_BG_PRIO(sub_bg, 2, 1);
    G6_CLR_BG_PRIO(sub_bg, 3);
}
