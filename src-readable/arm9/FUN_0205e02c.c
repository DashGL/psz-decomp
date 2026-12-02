// FUN_0205e02c - readable. matched: src/arm9/FUN_0205e02c.c
/* Return the VRAM bank bitmask currently assigned to main BG extended palettes. */
#include <psz_nns_g3d.h>

s32 GX_GetBankForBGExtPltt(void)
{
    return g_GxVramBankTable.bg_ext_pltt_mask;
}
