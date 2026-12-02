// FUN_0200d8b0 - readable. matched: src/arm9/FUN_0200d8b0.c
/* Configure extended track muting with explicit mute flags on an attached sequence player. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetTrackMuteEx(NnsSndHandle *snd_handle, u16 track_bit_mask, u16 mute_flags)
{
    if (snd_handle->player) {
        snd_handle->player->mute_mode = NNS_SND_PLAYER_MUTE_EX;
        snd_handle->player->mute_track_mask = track_bit_mask;
        snd_handle->player->mute_flags = mute_flags;
    }
}
