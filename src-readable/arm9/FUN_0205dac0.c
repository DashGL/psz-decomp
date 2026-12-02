// FUN_0205dac0 - readable. matched: src/arm9/FUN_0205dac0.c
/* Map the specified VRAM bank bitmask to LCDC mode and record it in the LCDC mask. */
#include <psz_nns_g3d.h>

void GX_SetBankForLCDC(u32 bank_mask)
{
    g_GxVramLcdcMask |= bank_mask;
    GXi_EnableBanksForLCDC(bank_mask);
}
