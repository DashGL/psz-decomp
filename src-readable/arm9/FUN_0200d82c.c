// FUN_0200d82c - readable. matched: src/arm9/FUN_0200d82c.c
/* Forward a sequence tempo-ratio update to the hardware sound driver for an attached handle. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetTempoRatio(NnsSndHandle *snd_handle, u32 tempo_ratio)
{
    if (!snd_handle->player)
        return;
    SND_SetPlayerTempoRatio(snd_handle->player->player_no, tempo_ratio);
}
