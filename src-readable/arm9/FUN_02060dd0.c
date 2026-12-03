// FUN_02060dd0 - readable. matched: src/arm9/FUN_02060dd0.c
/* Round-robin select the next active MultiBoot file slot, fetch or schedule its next block, and transmit it. */
#define FB_SELF_02060DD0
#include "psz_arm9_final_b.h"

u32 MB_SendNextBlock(void)
{
    FbMbSegResult seg_info;
    FbMbBlockHeader block_hdr;
    u8 slot_try, *encoded;
    u32 src_addr;
    FbMbCacheOwner *owner;

    if (!g_FbMbWorkPtr->enabled)
        return 21;

    for (slot_try = 0; slot_try < 16; slot_try++) {
        g_FbMbWorkPtr->cur = FB_U8((g_FbMbWorkPtr->cur + 1) % 16);
        if (g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur].active && g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur].send_mask)
            break;
    }
    if (slot_try == 16)
        return 21;

    FbMb_PrepareSlot(g_FbMbWorkPtr->cur);
    if (!FbMb_CalcNextSegment(&seg_info, g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur].seg_base, g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur].cur_block, &g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur]))
        return 21;

    block_hdr.kind = 4;
    block_hdr.slot = g_FbMbWorkPtr->cur;
    block_hdr.index = g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur].cur_block;
    encoded = FbMb_EncodeBlockHeader(&block_hdr, g_FbMbWorkPtr);
    src_addr = seg_info.position - FB_MB_CONST_STATE()->slots[FB_MB_CONST_STATE()->cur].seg_base[seg_info.segment] + FB_MB_CONST_STATE()->slots[FB_MB_CONST_STATE()->cur].seg_addr[seg_info.segment];
    owner = FB_MB_CONST_STATE()->slots[FB_MB_CONST_STATE()->cur].owner;

    if (!FbMb_ReadCacheBlock(owner, src_addr, encoded, seg_info.length)) {
        FbMbTask *task = &g_FbMbWorkPtr->task;

        if (!FbMb_IsTaskBusy(task)) {
            if (owner->count)
                owner->count--;
            else {
                FbMbCacheRec *recs = owner->recs;
                FbMbCacheRec *best = 0;
                int rec_idx;

                for (rec_idx = 0; rec_idx < 4; rec_idx++) {
                    if (recs[rec_idx].state == 2 && (!best || best->offset > recs[rec_idx].offset))
                        best = &recs[rec_idx];
                }
                if (!best)
                    FbOs_Terminate();
                owner->count = 2;
                best->state = 1;
                best->offset = src_addr & ~31u;
                task->rec = best;
                task->owner = owner;
                FbMb_ScheduleTask(task, FbMb_CacheLoadTask, 0, 4);
            }
        }
        return 21;
    }
    return FbMb_SendMpBlock(seg_info.length + 6, g_FbMbWorkPtr->slots[g_FbMbWorkPtr->cur].send_mask, g_FbMbWorkPtr);
}
