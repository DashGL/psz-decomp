// FUN_02037dd4 - readable. matched: src/arm9/FUN_02037dd4.c
/* Find a non-full ResTexBindBlock or allocate and append a fresh 24-entry block. */
#include <psz_resmgr.h>

ResTexBindBlock *ResMgr_GetOrAllocBindBlock(ResMgr *mgr)
{
    ResTexBindBlock *prev_blk = 0;
    ResTexBindBlock *cur_blk = mgr->bind_head;

    while (cur_blk) {
        if (!ResTexBindBlock_IsFullBool(cur_blk))
            return cur_blk;
        prev_blk = cur_blk;
        cur_blk = cur_blk->next;
    }
    cur_blk = psz_new(RESMGR_TEX_BIND_BLOCK_BYTES);
    if (cur_blk)
        ResTexBindBlock_ResetPairs(cur_blk);
    if (prev_blk)
        prev_blk->next = cur_blk;
    else
        mgr->bind_head = cur_blk;
    return cur_blk;
}
