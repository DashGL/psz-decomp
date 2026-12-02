// FUN_020102fc - readable. matched: src/arm9/FUN_020102fc.c
/* Look up a stream in the active sound archive and prepare it for playback at the given offset. */
#include <psz_sdk_arm.h>

s32 NNS_SndArcStrmPrepare(NnsSndStrmHandle *strm_handle, u32 strm_no, u32 start_offset)
{
    NnsSndArcStrmInfo *strm_info = NNS_SndArcGetStrmInfo(strm_no);

    if (!strm_info)
        return 0;
    return NNSi_SndArcStrmPrepareEx(strm_handle, strm_info, strm_info->player_no,
        strm_info->player_prio, strm_no, start_offset, 0, 0, 0, 0);
}
