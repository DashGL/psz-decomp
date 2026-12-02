// FUN_02037e2c - readable. matched: src/arm9/FUN_02037e2c.c
/* Free every ResTexBindBlock in ResMgr's deferred bind list and clear bind_head. */
#include <psz_resmgr.h>

void ResMgr_FreeBindBlocks(ResMgr *mgr)
{
    ResTexBindBlock *blk = mgr->bind_head;

    while (blk) {
        ResTexBindBlock *dead_blk = blk;
        blk = blk->next;
        psz_delete(dead_blk);
    }
    mgr->bind_head = 0;
}
