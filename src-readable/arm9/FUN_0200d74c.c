// FUN_0200d74c - readable. matched: src/arm9/FUN_0200d74c.c
/* Stop the sequence currently attached to a sound handle with the requested fade duration. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerStopSeq(NnsSndHandle *snd_handle, s32 fade_frames)
{
    NNSi_SndPlayerStopSeq(snd_handle->player, fade_frames);
}
