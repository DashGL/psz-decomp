// FUN_0206971c - readable. matched: src/arm9/FUN_0206971c.c
/* Enqueue an ARM7 sound command to update volume on locked sound channels. */
#include <psz_nns_g3d.h>

void SND_SetChannelVolume(u32 ch_bitmask, u32 vol_param)
{
    SND_PushCommand(SND_CMD_SET_CH_VOLUME, ch_bitmask, vol_param, 0, 0);
}
