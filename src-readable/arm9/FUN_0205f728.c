// FUN_0205f728 - readable. matched: src/arm9/FUN_0205f728.c
/* Disable sub-screen OBJ extended palette VRAM bank for CPU access and save its mask. */
#include <psz_nns_g3d.h>

void GXS_BeginLoadOBJExtPltt(void)
{
    g_GxExtPlttState.sub_obj_bank = GXS_DisableBankForOBJExtPltt();
}
