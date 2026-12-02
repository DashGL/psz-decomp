// FUN_020695d0 - readable. matched: src/arm9/FUN_020695d0.c
/* Enqueue an ARM7 sound command to configure a PSG square-wave hardware channel. */
#include <psz_nns_g3d.h>

void SND_SetupChannelPsg(u32 ch_no, u32 duty_flags)
{
    SND_PushCommand(SND_CMD_SETUP_PSG, ch_no, duty_flags, 0, 0);
}
