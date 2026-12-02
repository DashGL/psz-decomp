// FUN_0200d84c - readable. matched: src/arm9/FUN_0200d84c.c
/* Forward a per-track volume update to the hardware sound driver for an attached handle. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetTrackVolume(NnsSndHandle *snd_handle, u32 track_bit_mask, u32 volume)
{
    if (!snd_handle->player)
        return;
    SND_SetTrackVolume(snd_handle->player->player_no, track_bit_mask, volume);
}
