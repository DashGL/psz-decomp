// FUN_0206a18c - readable. matched: src/arm9/FUN_0206a18c.c
/* Invalidate DCache and read a sequence player's local variable from shared sound work. */
#include <psz_nns_g3d.h>

s32 SND_GetPlayerLocalVariable(u32 player_no, u32 var_no)
{
    DC_InvalidateRange(&g_SndSharedWork->players[player_no].local_vars[var_no], 2);
    return g_SndSharedWork->players[player_no].local_vars[var_no];
}
