// FUN_020521e8 - readable. matched: src/arm9/FUN_020521e8.c
/* Configure display VRAM preset H (2D main BG/OBJ banks and OAM shadow clear). */
#include <psz_game_v6.h>

void VramPreset_SetupModeH(void)
{
    G6BgCntRegs main_bg = G6_MAIN_BG_CNT;
    G6BgCntRegs sub_bg = G6_SUB_BG_CNT;

    Display_ResetVramCommon();
    Gx_SetBankForBG(1);
    G6_VRAM_CLEAR_FAST(G6_VRAM_MAIN_BG_ADDR, G6_VRAM_MAIN_BG_SIZE);
    Gx_SetBankForOBJ(2);
    Gx_SetBankForSubBG(4);
    Gx_SetBankForSubOBJ(8);
    Gx_SetBankForSubBGExtPltt(128);
    G6_CLR_BG_PRIO(main_bg, 0);
    G6_CLR_BG_PRIO(main_bg, 1);
    G6_SET_BG_PRIO(main_bg, 2, 2);
    G6_SET_BG_PRIO(main_bg, 3, 3);
    G6_SET_BG_PRIO(sub_bg, 0, 1);
    G6_CLR_BG_PRIO(sub_bg, 1);
    G6_SET_BG_PRIO(sub_bg, 2, 2);
    G6_SET_BG_PRIO(sub_bg, 3, 3);
    G6_VRAM_CLEAR_FAST(Display_GetOamShadowBuf(), G6_OAM_SHADOW_SIZE);
}
