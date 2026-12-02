// FUN_02051e58 - readable. matched: src/arm9/FUN_02051e58.c
/* Configure display VRAM preset B (main BG/OBJ split with 3D tex and sub ext palette). */
#include <psz_game_v6.h>

void VramPreset_SetupModeB(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    G6_VRAM_CLEAR_FAST(G6_VRAM_MAIN_BG_ADDR, G6_VRAM_MAIN_BG_SIZE);
    G6_VRAM_CLEAR_FAST(G6_PLTT_MAIN_ADDR, G6_PLTT_BG_SIZE);
    Gx_SetBankForBG(1);
    Gx_SetBankForOBJ(48);
    Gx_SetBankForTex(2);
    Gx_SetBankForTexPltt(64);
    Gx_SetBankForSubBG(4);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBGExtPltt(128);
    G6_CLR_BG_PRIO(main_bg, 0);
    G6_SET_BG_PRIO(main_bg, 1, 3);
    G6_SET_BG_PRIO(main_bg, 2, 2);
    G6_SET_BG_PRIO(main_bg, 3, 1);
    G6_CLR_BG_PRIO(sub_bg, 0);
    G6_SET_BG_PRIO(sub_bg, 1, 1);
    G6_SET_BG_PRIO(sub_bg, 2, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
}
