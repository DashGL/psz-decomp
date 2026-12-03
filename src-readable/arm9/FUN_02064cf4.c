// FUN_02064cf4 - readable. matched: src/arm9/FUN_02064cf4.c
/* Return TRUE if every expected file block bit is set in the 1-based child slot's receive mask. */
#include "psz_nitro_arm_v3.h"

s32 MBi_IsAllBlocksReceived(u32 child_aid)
{
    u16 blk_idx;
    for (blk_idx = 0; blk_idx < g_MbFileInfoWork.block_count; blk_idx++) {
        if (!(g_MbFileInfoWork.table->recv_flags[child_aid - 1] & (1 << blk_idx)))
            return FALSE;
    }
    return TRUE;
}
