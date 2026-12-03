// FUN_0200ea9c - readable. matched: src/arm9/FUN_0200ea9c.c
/* Mount an in-memory SDAT sound archive, resolve SYMB/INFO/FAT pointers and file addresses, and set current. */
#include "psz_sdk_arm_v4.h"

NnsV4SndArc **NNS_SndArcInitOnMemory(NnsV4SndArc *arc, u32 image_addr)
{
    u32 offset, file_idx;
    NnsV4SndArcFatBlock *fat_blk;

    NNS_V4_MI_COPY32(SDK_V4_PTR(image_addr), arc, NNS_V4_SND_ARC_HEADER_SIZE);
    offset = arc->info_offset;
    arc->info = !offset ? 0 : image_addr + offset;
    offset = arc->fat_offset;
    arc->fat = !offset ? 0 : SDK_V4_PTR(image_addr + offset);
    offset = arc->symb_offset;
    arc->symb = !offset ? 0 : image_addr + offset;
    arc->load_block_size = 0;
    fat_blk = arc->fat;
    for (file_idx = 0; file_idx < fat_blk->count; file_idx++) {
        NnsV4SndArcFatEntry *entry = &fat_blk->files[file_idx];
        offset = entry->file_offset;
        entry->mem_ptr = !offset ? 0 : image_addr + offset;
        fat_blk = arc->fat;
    }
    arc->file_open_flag = 0;
    g_NnsV4SndCurArc = arc;
    return &g_NnsV4SndCurArc;
}
