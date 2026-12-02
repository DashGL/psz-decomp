// FUN_0206a210 - readable. matched: src/arm9/FUN_0206a210.c
/* Invalidate DCache and read the ARM7-updated active channel bitmask from shared sound work. */
#include <psz_nns_g3d.h>

u32 SND_GetChannelStatus(void)
{
    DC_InvalidateRange(&g_SndSharedWork->channel_status, 4);
    return g_SndSharedWork->channel_status;
}
