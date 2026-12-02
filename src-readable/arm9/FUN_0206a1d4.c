// FUN_0206a1d4 - readable. matched: src/arm9/FUN_0206a1d4.c
/* Invalidate DCache and read a global sound sequence variable from shared sound work. */
#include <psz_nns_g3d.h>

s32 SND_GetPlayerGlobalVariable(u32 var_no)
{
    DC_InvalidateRange(&g_SndSharedWork->global_vars[var_no], 2);
    return g_SndSharedWork->global_vars[var_no];
}
