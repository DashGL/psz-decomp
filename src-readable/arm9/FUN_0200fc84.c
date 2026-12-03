// FUN_0200fc84 - readable. matched: src/arm9/FUN_0200fc84.c
/* Load a single wave entry from an SDAT wave archive into the sound heap, flush DCache, and assign it. */
#include "psz_sdk_arm_v4.h"

s32 NNSi_SndArcLoadWaveArcSingle(NnsV4SndWaveArc *wave_arc, u32 wave_idx, u32 file_id, void *snd_heap)
{
    u32 wave_size;
    u32 wave_start;
    void *wave_buf;

    if (NITRO_V4_SndGetWaveData(wave_arc, wave_idx))
        return 1;
    {
        u32 wave_count = NITRO_V4_SndGetWaveCount(wave_arc);
        u32 *table_slot = SDK_V4_U32_PTR(SDK_V4_ADD_BYTES(wave_arc, (wave_arc->table_head_idx + wave_idx) << 2));
        wave_start = table_slot[NNS_V4_SND_WAVE_OFFSET_BASE];
        wave_size = ((wave_idx < wave_count - 1) ? table_slot[NNS_V4_SND_WAVE_NEXT_BASE] : wave_arc->file_size) - wave_start;
    }
    if (!snd_heap)
        return 0;
    wave_buf = NNS_V4_SndHeapAlloc(snd_heap, wave_size + NNS_V4_SND_WAVE_ALLOC_PAD,
                                   NNS_V4_SndWaveArcDisposeCb, wave_arc, wave_idx);
    if (!wave_buf)
        return 0;
    if (SDK_V4_U32(NNS_SndArcReadFile(file_id, wave_buf, SDK_V4_S32(wave_size), wave_start)) != wave_size)
        return 0;
    NITRO_V4_DcFlushRange(wave_buf, wave_size);
    NITRO_V4_SndAssignWaveData(wave_arc, wave_idx, wave_buf);
    return 1;
}
