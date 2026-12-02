// FUN_0205dfc8 - readable. matched: src/arm9/FUN_0205dfc8.c
/* Reset sub-screen OBJ VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForSubOBJ(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_SUB_OBJ_ADDR);
}
