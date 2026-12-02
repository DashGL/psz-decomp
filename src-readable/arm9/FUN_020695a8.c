// FUN_020695a8 - readable. matched: src/arm9/FUN_020695a8.c
/* Enqueue an ARM7 sound command to configure a PCM hardware channel. */
#include <psz_nns_g3d.h>

void SND_SetupChannelPcm(u32 ch_no, u32 format_flags, u32 wave_addr)
{
    SND_PushCommand(SND_CMD_SETUP_PCM, ch_no, format_flags, wave_addr, 0);
}
