// FUN_02010d3c - readable. matched: src/arm9/FUN_02010d3c.c
/* Query the stream callback for the next stream to switch to, open it if compatible, and update offset flags. */
#include "psz_sdk_arm_v4.h"

void NNSi_SndArcStrmSwitchNext(NnsV4SndArcStrmSwitchCtx *strm)
{
    u32 cb_info[2];
    u64 next_param;
    s32 *strm_info;

    cb_info[0] = strm->player_no;
    cb_info[1] = strm->strm_no;
    next_param = strm->strm_no;
    if (!strm->callback(0, cb_info, &next_param, strm->cb_arg))
        return;
    strm_info = NNS_V4_SndArcGetStrmInfo(SDK_V4_U32(next_param));
    if (!strm_info)
        return;
    {
        u8 prev_fmt = strm->strm_format;
        u16 prev_rate = strm->sample_rate;
        strm->close_fn(strm);
        NNS_V4_SndArcStrmSetupFile(strm, *strm_info);
        if (!strm->open_fn(strm, *strm_info))
            return;
        if (prev_rate != strm->sample_rate)
            return;
        if (!prev_fmt && strm->strm_format)
            return;
        if (prev_fmt && !strm->strm_format)
            return;
    }
    strm->strm_no = SDK_V4_U32(next_param);
    strm->start_offset = SDK_V4_U32((SDK_V4_U64(strm->sample_rate) * SDK_V4_U32(next_param >> 32)) / 1000ULL);
    if (strm->start_offset && strm->strm_format == NNS_V4_SND_STRM_FMT_ADPCM)
        strm->flags |= NNS_V4_SND_STRM_FLAG_OFFSET;
    else
        strm->flags &= ~NNS_V4_SND_STRM_FLAG_OFFSET;
    strm->flags &= ~NNS_V4_SND_STRM_FLAG_SWITCH;
}
