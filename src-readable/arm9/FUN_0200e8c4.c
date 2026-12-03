// FUN_0200e8c4 - readable. matched: src/arm9/FUN_0200e8c4.c
/* Read an SDAT file header and optionally allocate and load INFO, FAT, and SYMB blocks into a sound heap. */
#include "psz_sdk_arm_v4.h"

u32 NNS_SndArcSetup(NnsV4SndArc *arc, void *snd_heap, u32 load_symb)
{
    void *block_mem;
    u32 read_len;

    if (!NITRO_V4_FsSeekFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), 0, 0))
        return 0;
    if (NITRO_V4_FsReadFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), arc, NNS_V4_SND_ARC_HEADER_SIZE)
        != NNS_V4_SND_ARC_HEADER_SIZE)
        return 0;
    if (snd_heap) {
        block_mem = NNS_V4_SndHeapAlloc(snd_heap, arc->info_size, SDK_V4_PTR(g_NnsV4SndArcInfoDisposeCb), arc, 0);
        arc->info = SDK_V4_U32(block_mem);
        if (!block_mem)
            return 0;
        if (!NITRO_V4_FsSeekFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), arc->info_offset, 0))
            return 0;
        read_len = NITRO_V4_FsReadFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), SDK_V4_PTR(arc->info), arc->info_size);
        if (read_len != arc->info_size)
            return 0;
        block_mem = NNS_V4_SndHeapAlloc(snd_heap, arc->fat_size, SDK_V4_PTR(g_NnsV4SndArcFatDisposeCb), arc, 0);
        arc->fat = block_mem;
        if (!block_mem)
            return 0;
        if (!NITRO_V4_FsSeekFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), arc->fat_offset, 0))
            return 0;
        read_len = NITRO_V4_FsReadFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), arc->fat, arc->fat_size);
        if (read_len != arc->fat_size)
            return 0;
        if (load_symb && arc->symb_size) {
            block_mem = NNS_V4_SndHeapAlloc(snd_heap, arc->symb_size, SDK_V4_PTR(g_NnsV4SndArcSymbDisposeCb), arc, 0);
            arc->symb = SDK_V4_U32(block_mem);
            if (!block_mem)
                return 0;
            if (!NITRO_V4_FsSeekFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), arc->symb_offset, 0))
                return 0;
            read_len = NITRO_V4_FsReadFile(SDK_V4_ADD_BYTES(arc, NNS_V4_SND_ARC_FS_FILE_OFF), SDK_V4_PTR(arc->symb), arc->symb_size);
            if (read_len != arc->symb_size)
                return 0;
        }
    }
    return 1;
}
