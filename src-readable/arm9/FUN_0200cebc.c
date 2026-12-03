// FUN_0200cebc - readable. matched: src/arm9/FUN_0200cebc.c
/* Enable or disable 3D hardware anti-aliasing bit in DISP3DCNT while preserving reserved bits. */
#include "psz_arm9_final_a.h"

void FaDisplay_Set3DFogEnable(int enabled)
{
    FaVu16 *disp3d = &FA_REG_DISP3DCNT;
    if (enabled)
        *disp3d = (*disp3d & FA_DISP3DCNT_FOG_MASK) | FA_DISP3DCNT_FOG_ENABLE_BIT;
    else
        *disp3d = *disp3d & FA_DISP3DCNT_FOG_CLEAR_MASK;
}
