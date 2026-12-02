// FUN_0200d88c - readable. matched: src/arm9/FUN_0200d88c.c
/* Configure standard track muting on the sequence player attached to a sound handle. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetTrackMute(NnsSndHandle *snd_handle, u16 track_bit_mask)
{
    if (snd_handle->player) {
        snd_handle->player->mute_mode = NNS_SND_PLAYER_MUTE_OFF_OR_NORMAL;
        snd_handle->player->mute_track_mask = track_bit_mask;
    }
}
