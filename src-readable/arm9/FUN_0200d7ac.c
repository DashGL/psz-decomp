// FUN_0200d7ac - readable. matched: src/arm9/FUN_0200d7ac.c
/* Initialize a sound handle to an unattached empty state. */
#include <psz_sdk_arm.h>

void NNS_SndHandleInit(NnsSndHandle *snd_handle)
{
    snd_handle->player = 0;
}
