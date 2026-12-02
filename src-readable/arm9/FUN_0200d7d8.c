// FUN_0200d7d8 - readable. matched: src/arm9/FUN_0200d7d8.c
/* Set the external priority/volume byte on the sequence player attached to a sound handle. */
#include <psz_sdk_arm.h>

void NNS_SndPlayerSetPlayerPriority(NnsSndHandle *snd_handle, u8 ext_val)
{
    if (snd_handle->player)
        snd_handle->player->ext_volume = ext_val;
}
