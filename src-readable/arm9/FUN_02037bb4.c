// FUN_02037bb4 - readable. matched: src/arm9/FUN_02037bb4.c
/* Append a newly registered texture handle to the deferred VRAM upload bind block. */
#include <psz_resmgr.h>

void ResMgr_QueueTexLoad(ResMgr *mgr, u16 tex_id)
{
    ResTexBindBlock *blk = ResMgr_GetOrAllocBindBlock(mgr);
    u32 idx;

    if (!blk)
        return;
    idx = blk->count;
    blk->count = idx + 1;
    blk->pairs[idx].tex_id = tex_id;
}
