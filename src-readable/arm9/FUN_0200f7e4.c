// FUN_0200f7e4 - readable. matched: src/arm9/FUN_0200f7e4.c
/* Allocate a sound-heap block for an SDAT file, read the file into it, flush DCache, and return the buffer. */
#include "psz_sdk_arm_v4.h"

void *NNSi_SndArcLoadFile(u32 file_id, void (*dispose_cb)(void), void *data1, u32 data2, void *snd_heap)
{
    s32 file_size = NNS_V4_SndArcGetFileSize(file_id);
    void *file_buf;

    if (!file_size)
        return 0;
    if (!snd_heap)
        return 0;
    file_buf = NNS_V4_SndHeapAlloc(snd_heap, file_size + NNS_V4_SND_WAVE_ALLOC_PAD, dispose_cb, data1, data2);
    if (!file_buf)
        return 0;
    if (file_size != NNS_SndArcReadFile(file_id, file_buf, file_size, 0))
        return 0;
    NITRO_V4_DcFlushRange(file_buf, file_size);
    return file_buf;
}
