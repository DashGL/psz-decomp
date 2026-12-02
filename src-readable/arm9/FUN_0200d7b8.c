// FUN_0200d7b8 - readable. matched: src/arm9/FUN_0200d7b8.c
/* Detach a sound handle from its active sequence player if one is attached. */
#include <psz_sdk_arm.h>

void NNS_SndHandleReleaseSound(NnsSndHandle *snd_handle)
{
    if (snd_handle->player) {
        snd_handle->player->handle = 0;
        snd_handle->player = 0;
    }
}
