// FUN_0205202c - readable. matched: src/arm9/FUN_0205202c.c
/* Configure display VRAM preset E (main BG bank first, main BG prio 1/0/1/3). */
#include <psz_game_v6.h>

void VramPreset_SetupModeE(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    Gx_SetBankForBG(48);
    G6_VRAM_CLEAR_FAST(G6_VRAM_MAIN_BG_ADDR, G6_VRAM_MAIN_BG_SIZE);
    G6_VRAM_CLEAR_FAST(G6_PLTT_MAIN_ADDR, G6_PLTT_BG_SIZE);
    Gx_SetBankForTex(3);
    Gx_SetBankForTexPltt(64);
    Gx_SetBankForSubBG(4);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBGExtPltt(128);
    G6_SET_BG_PRIO(main_bg, 0, 1);
    G6_CLR_BG_PRIO(main_bg, 1);
    G6_SET_BG_PRIO(main_bg, 2, 1);
    G6_SET_BG_PRIO(main_bg, 3, 3);
    G6_SET_BG_PRIO(sub_bg, 0, 2);
    G6_SET_BG_PRIO(sub_bg, 1, 1);
    G6_CLR_BG_PRIO(sub_bg, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
}
