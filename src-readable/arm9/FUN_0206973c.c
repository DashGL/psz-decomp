// FUN_0206973c - readable. matched: src/arm9/FUN_0206973c.c
/* Enqueue an ARM7 sound command to update the frequency timer on locked sound channels. */
#include <psz_nns_g3d.h>

void SND_SetChannelTimer(u32 ch_bitmask, u32 timer_val)
{
    SND_PushCommand(SND_CMD_SET_CH_TIMER, ch_bitmask, timer_val, 0, 0);
}
