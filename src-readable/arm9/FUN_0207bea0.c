// FUN_0207bea0 - readable. matched: src/arm9/FUN_0207bea0.c
/* Enable or disable hardware 3D alpha blending in REG_DISP3DCNT while clearing swap/overflow bits. */
#include <psz_menu_sys.h>

void GxReg_SetDisp3dAlphaBlend(int alpha_enabled)
{
    GxReg_ToggleDisp3dAlpha(alpha_enabled);
}
