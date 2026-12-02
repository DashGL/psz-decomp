// FUN_02069650 - readable. matched: src/arm9/FUN_02069650.c
/* Enqueue an ARM7 sound command to configure a white-noise hardware channel. */
#include <psz_nns_g3d.h>

void SND_SetupChannelNoise(u32 ch_no, u32 vol_flags, u32 pan_flags, s32 timer_val)
{
    SND_PushCommand(SND_CMD_SETUP_NOISE, ch_no, vol_flags, pan_flags, timer_val);
}
