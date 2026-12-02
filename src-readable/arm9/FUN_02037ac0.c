// FUN_02037ac0 - readable. matched: src/arm9/FUN_02037ac0.c
/* Append a model handle needing embedded texture upload to the deferred bind block. */
#include <psz_resmgr.h>

void ResMgr_QueueModelTexLoad(ResMgr *mgr, u16 mdl_id)
{
    ResTexBindBlock *blk = ResMgr_GetOrAllocBindBlock(mgr);
    u32 idx;

    if (!blk)
        return;
    idx = blk->count;
    blk->count = idx + 1;
    blk->pairs[idx].mdl_id = mdl_id;
}
