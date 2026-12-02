// FUN_020103a0 - readable. matched: src/arm9/FUN_020103a0.c
/* Stop an attached archive stream player with the specified fade-out duration. */
#include <psz_sdk_arm.h>

void NNS_SndArcStrmStop(NnsSndStrmHandle *strm_handle, u32 fade_frames)
{
    if (!NnsSndStrmHandle_IsAttached(strm_handle))
        return;
    NNSi_SndArcStrmStopImpl(strm_handle->player, fade_frames);
}
