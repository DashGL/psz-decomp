// FUN_02010378 - readable. matched: src/arm9/FUN_02010378.c
/* Prepare and immediately start playback of an archive stream at the specified offset. */
#include <psz_sdk_arm.h>

s32 NNS_SndArcStrmStart(NnsSndStrmHandle *strm_handle, u32 strm_no, u32 start_offset)
{
    if (!NNS_SndArcStrmPrepare(strm_handle, strm_no, start_offset))
        return 0;
    NNS_SndArcStrmStartPrepared(strm_handle);
    return 1;
}
