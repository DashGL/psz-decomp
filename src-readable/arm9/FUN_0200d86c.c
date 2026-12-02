// FUN_0200d86c - readable. matched: src/arm9/FUN_0200d86c.c
/* Forward a per-track pitch bend update to the hardware sound driver for an attached handle. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetTrackPitch(NnsSndHandle *snd_handle, u32 track_bit_mask, u32 pitch)
{
    if (!snd_handle->player)
        return;
    SND_SetTrackPitch(snd_handle->player->player_no, track_bit_mask, pitch);
}
