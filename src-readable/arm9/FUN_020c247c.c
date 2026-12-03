// FUN_020c247c - readable. matched: src/arm9/FUN_020c247c.c
/* Claim a free 2D resource table slot and queue asynchronous .NCER and .NCGR file loads. */
#include "psz_upper_v7.h"

s32 Res2d_QueueAsyncCellAndChar(UpperRes2dTable *table, const char *base_path, u32 tag)
{
    s32 slot_idx;
    UpperRes2dSlot *entry;

    for (slot_idx = 0; slot_idx < UPPER_RES2D_TABLE_SLOTS; slot_idx++) {
        entry = table->slots[slot_idx];
        if (entry->slot_index != UPPER_RES2D_SLOT_FREE)
            continue;
        if (!entry->res_buffers)
            return 0;
        crt_strncpy(g_Res2dPathScratch, base_path, UPPER_RES2D_PATH_MAX);
        Upper7_StrNCat(g_Res2dPathScratch, g_ExtNcer, UPPER_RES2D_PATH_MAX);
        FsAsync_QueueIntoBuf(g_Res2dPathScratch, entry->res_buffers[0], UPPER7_FN_TO_VOIDPTR(&Res2d_OnNcerLoaded), entry);
        entry->task_ncer = FsAsync_GetLastTask();
        crt_strncpy(g_Res2dPathScratch, base_path, UPPER_RES2D_PATH_MAX);
        Upper7_StrNCat(g_Res2dPathScratch, g_ExtNcgr, UPPER_RES2D_PATH_MAX);
        entry->res_buffers[1] = FsAsync_QueueAllocAligned(g_Res2dPathScratch, UPPER7_FN_TO_VOIDPTR(&Res2d_OnNcgrLoaded), entry, UPPER_RES2D_FILE_ALIGN_NEG);
        entry->task_ncgr = FsAsync_GetLastTask();
        entry->slot_index = slot_idx;
        entry->tag = tag;
        entry->done_b = 0;
        entry->done_a = 0;
        entry->active = 1;
        return slot_idx;
    }
    return -1;
}
