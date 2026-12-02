// FUN_02037d4c - readable. matched: src/arm9/FUN_02037d4c.c
/* Record a deferred (tex_id, mdl_id) bind pair in the ResMgr bind block list. */
#include <psz_resmgr.h>

int ResMgr_QueueDeferredTexBind(ResMgr *mgr, u32 mdl_id, u32 tex_id)
{
    ResTexBindBlock *blk = mgr->bind_head;

    while (blk) {
        int idx;

        ResTexBindBlock_FindTexIdx(blk, tex_id, idx);
        if (idx >= 0) {
            if (ResTexBind_ValIsNoneBool(blk->pairs[idx])) {
                blk->pairs[idx].mdl_id = mdl_id;
                return 1;
            }
            if (ResTexBind_ValMatchesBool(blk->pairs[idx], mdl_id))
                return 1;
        }
        blk = blk->next;
    }
    blk = ResMgr_GetOrAllocBindBlock(mgr);
    if (blk) {
        blk->pairs[blk->count].tex_id = tex_id;
        blk->pairs[blk->count].mdl_id = mdl_id;
        blk->count++;
        return 1;
    }
    return 0;
}
