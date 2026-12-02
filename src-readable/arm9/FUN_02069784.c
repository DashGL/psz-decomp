// FUN_02069784 - readable. matched: src/arm9/FUN_02069784.c
/* Enqueue an ARM7 sound command to unlock direct sound channels. */
#include <psz_nns_g3d.h>

void SND_UnlockChannel(u32 ch_bitmask, u32 flags)
{
    SND_PushCommand(SND_CMD_UNLOCK_CHANNEL, ch_bitmask, flags, 0, 0);
}
