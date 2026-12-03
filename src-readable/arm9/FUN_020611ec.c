// FUN_020611ec - readable. matched: src/arm9/FUN_020611ec.c
/* Advance or resync a child's current Multiboot block index relative to its requested target block. */
#include "psz_nitro_arm_v3.h"

void MBi_AdvanceChildBlockIndex(u32 child_idx)
{
    u16 target_blk;
    u16 cur_blk;
    MBParentWork *shifted;

    if (!(g_MbActiveChildBitmap & (1u << child_idx)))
        return;
    shifted = MB_PARENT_SHIFTED(child_idx);
    if (!shifted->child_slots[0].active || !shifted->child_slots[0].block_count)
        return;
    cur_blk = shifted->child_slots[0].cur_block;
    target_blk = shifted->child_slots[0].target_block;
    if (target_blk <= cur_blk && cur_blk <= target_blk + 2) {
        shifted->child_slots[0].cur_block = N3_U16(cur_blk + 1);
        return;
    }
    shifted->child_slots[0].cur_block = target_blk;
}
