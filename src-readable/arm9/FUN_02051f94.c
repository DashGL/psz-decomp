// FUN_02051f94 - readable. matched: src/arm9/FUN_02051f94.c
/* Configure display VRAM preset D (main BG + 3D tex banks, main BG prio 1/0/2/3). */
#include <psz_game_v6.h>

void VramPreset_SetupModeD(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    G6_VRAM_CLEAR_FAST(G6_VRAM_MAIN_BG_ADDR, G6_VRAM_MAIN_BG_SIZE);
    G6_VRAM_CLEAR_FAST(G6_PLTT_MAIN_ADDR, G6_PLTT_BG_SIZE);
    Gx_SetBankForBG(48);
    Gx_SetBankForTex(3);
    Gx_SetBankForTexPltt(64);
    Gx_SetBankForSubBG(4);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBGExtPltt(128);
    G6_SET_BG_PRIO(main_bg, 0, 1);
    G6_CLR_BG_PRIO(main_bg, 1);
    G6_SET_BG_PRIO(main_bg, 2, 2);
    G6_SET_BG_PRIO(main_bg, 3, 3);
    G6_SET_BG_PRIO(sub_bg, 0, 2);
    G6_SET_BG_PRIO(sub_bg, 1, 1);
    G6_CLR_BG_PRIO(sub_bg, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
}
