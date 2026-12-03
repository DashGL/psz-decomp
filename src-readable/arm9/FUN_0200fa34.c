// FUN_0200fa34 - readable. matched: src/arm9/FUN_0200fa34.c
/* Load an SDAT wave archive header and offset table into the sound heap, clear wave pointers, and cache it. */
#include "psz_sdk_arm_v4.h"

NnsV4SndWaveArcHeader *NNSi_SndArcLoadWaveArcTable(u32 file_id, void *snd_heap, s32 use_cache)
{
    u32 table_both;
    NnsV4SndWaveArcHeader *wave_arc;
    u32 table_bytes;

    wave_arc = NNS_V4_SndArcGetFileAddress(file_id);
    if (!wave_arc) {
        u32 read_bytes;
        if (SDK_V4_U32(NNS_SndArcReadFile(file_id, SDK_V4_U8_PTR(&g_NnsV4SndWaveTmpHdr),
                                          NNS_V4_SND_WAVE_HDR_SIZE, 0)) != NNS_V4_SND_WAVE_HDR_SIZE)
            return 0;
        table_bytes = g_NnsV4SndWaveTmpHdrAlt.wave_count * 4;
        table_both = table_bytes * 2;
        if (!snd_heap)
            return 0;
        wave_arc = NNS_V4_SndHeapAlloc(snd_heap, table_both + NNS_V4_SND_WAVE_ALLOC_HDR,
                                       NNS_V4_SndWaveArcTableDispose,
                                       use_cache ? NNS_V4_SndArcGetCurrent() : 0, file_id);
        if (!wave_arc)
            return 0;
        read_bytes = NNS_SndArcReadFile(file_id, SDK_V4_U8_PTR(wave_arc),
                                        SDK_V4_S32(table_bytes + NNS_V4_SND_WAVE_HDR_SIZE), 0);
        if (read_bytes != table_bytes + NNS_V4_SND_WAVE_HDR_SIZE)
            return 0;
        NITRO_V4_MiCpuCopy8(SDK_V4_ADD_BYTES(wave_arc, NNS_V4_SND_WAVE_HDR_SIZE),
                            SDK_V4_ADD_BYTES(SDK_V4_ADD_BYTES(wave_arc, NNS_V4_SND_WAVE_HDR_SIZE), wave_arc->wave_count * 4),
                            table_bytes);
        NITRO_V4_MiCpuClear8(SDK_V4_ADD_BYTES(wave_arc, NNS_V4_SND_WAVE_HDR_SIZE), 0, table_bytes);
        NITRO_V4_DcFlushRange(wave_arc, table_both + NNS_V4_SND_WAVE_HDR_SIZE);
        if (use_cache)
            NNS_V4_SndArcSetFileAddress(file_id, wave_arc);
    }
    return wave_arc;
}
