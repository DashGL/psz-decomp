// FUN_0205f66c - readable. matched: src/arm9/FUN_0205f66c.c
/* Disable sub-screen BG extended palette VRAM bank for CPU access and save its mask. */
#include <psz_nns_g3d.h>

void GXS_BeginLoadBGExtPltt(void)
{
    g_GxExtPlttState.sub_bg_bank = GXS_DisableBankForBGExtPltt();
}
