// FUN_0200f758 - readable. matched: src/arm9/FUN_0200f758.c
/* Load or look up a sound archive wave archive by index, respecting single-wave loading flags. */
#include <psz_sdk_arm_v3.h>

s32 NNSi_SndArcLoadWaveArc(u32 wave_arc_no, u32 load_flag, void *heap, u32 set_addr, void **out_addr)
{
    NnsV3SndArcWaveArcInfo *info = NNS_SndArcGetWaveArcInfo(wave_arc_no);
    void *loaded_addr;

    if (!info)
        return NNS_V3_SND_ARC_ERR_NO_INFO;
    if (load_flag & NNS_V3_SND_ARC_LOAD_WAVE) {
        if (info->flags & NNS_V3_SND_ARC_WAVE_SINGLE_FLAG)
            loaded_addr = NNSi_SndArcLoadWaveArcSingle(info->file_id, heap, set_addr);
        else
            loaded_addr = NNS_SndArcLoadWaveArc(info->file_id, heap, set_addr);
        if (!loaded_addr)
            return NNS_V3_SND_ARC_ERR_LOAD_FAIL;
    } else
        loaded_addr = NNS_SndArcGetFileAddress(info->file_id);
    if (out_addr)
        *out_addr = loaded_addr;
    return NNS_V3_SND_ARC_ERR_OK;
}
