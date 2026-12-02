// FUN_02010358 - readable. matched: src/arm9/FUN_02010358.c
/* Mark a prepared stream handle as started if a stream player is attached. */
#include <psz_sdk_arm.h>

void NNS_SndArcStrmStartPrepared(NnsSndStrmHandle *strm_handle)
{
    if (!NnsSndStrmHandle_IsAttached(strm_handle))
        return;
    strm_handle->player->state.bits.start_flag = 1;
}
