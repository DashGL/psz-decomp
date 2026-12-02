// FUN_020103bc - readable. matched: src/arm9/FUN_020103bc.c
/* Set the target volume on the archive stream player attached to a stream handle. */
#include <psz_sdk_arm.h>

void NNS_SndArcStrmSetVolume(NnsSndStrmHandle *strm_handle, u32 volume)
{
    if (!NnsSndStrmHandle_IsAttached(strm_handle))
        return;
    strm_handle->player->volume = volume;
}
