// FUN_0205def4 - readable. matched: src/arm9/FUN_0205def4.c
/* Reset main OBJ VRAM bank assignments and return the previously mapped bank mask. */
#include <psz_nns_g3d.h>

u32 GX_ResetBankForOBJ(void)
{
    return GXi_ResetVramBank(GX_VRAM_SLOT_OBJ_ADDR);
}
