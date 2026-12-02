// FUN_0206a160 - readable. matched: src/arm9/FUN_0206a160.c
/* Invalidate DCache and read the ARM7-updated active player bitmask from shared sound work. */
#include <psz_nns_g3d.h>

u32 SND_GetPlayerStatus(void)
{
    DC_InvalidateRange(&g_SndSharedWork->player_status, 4);
    return g_SndSharedWork->player_status;
}
