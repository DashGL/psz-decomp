// FUN_0200d7ec - readable. matched: src/arm9/FUN_0200d7ec.c
/* Set the base volume on the sequence player attached to a sound handle. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetVolume(NnsSndHandle *snd_handle, u8 volume)
{
    if (snd_handle->player)
        snd_handle->player->init_volume = volume;
}
