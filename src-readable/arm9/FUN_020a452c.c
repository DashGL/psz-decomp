// FUN_020a452c - readable. matched: src/arm9/FUN_020a452c.c
/* Configure PictoChat BG3 screen layout, load its background resource, and clear sub BG/OBJ VRAM. */
#include <psz_ui_v7.h>

#pragma opt_propagation off

void PictoBg_InitScreen(s32 arc_handle)
{
    s32 char_base;
    s32 scr_base;
    vu16 *bg3_reg;

    G2_SetVisiblePlaneMask(1);
    char_base = 0;
    scr_base = PICTO_BG3_SCREEN_BASE;
    G2_SetVisiblePlaneMask(8);
    bg3_reg = G2_SetBg3Control(0, 1, scr_base, char_base, 0);
    BgLayout_LoadRes(arc_handle, g_PictoBgResName, 3, scr_base, 0);
    G2_SetVisiblePlaneMask(2);
    PictoBg_SetupWindow(0, 0, 0x1e, 3, 0);
    UiV7_CpuClearFast(Gx_GetSubBgCharBase(), UIV7_PTR_SHIFT15(bg3_reg));
    UiV7_CpuClear8(Gx_GetSubObjCharBase(), PICTO_BG_CLEAR_CHAR_LEN);
}
