// FUN_0200d800 - readable. matched: src/arm9/FUN_0200d800.c
/* Start a smooth volume fade on an attached sequence player unless it is already fading out. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerMoveVolume(NnsSndHandle *snd_handle, s32 target_vol, s32 fade_frames)
{
    NnsSndSeqPlayer *seq_player;

    if (!snd_handle->player)
        return;
    seq_player = snd_handle->player;
    if (seq_player->status == NNS_SND_PLAYER_STATUS_FADEOUT)
        return;
    NNSi_SndFaderSet(&seq_player->fader, target_vol << NNS_SND_PLAYER_FADE_SHIFT, fade_frames);
}
