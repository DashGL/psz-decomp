// FUN_0204b268 - readable. matched: src/arm9/FUN_0204b268.c
/* Copy the seven halfwords of an effect request prefix in forward index order. */
#include <psz_stage_ext.h>

void FxReq_CopyPrefixLoop(FxReqPrefix *dst_req, const FxReqPrefix *src_req)
{
    s32 trail_idx;
    dst_req->kind = src_req->kind;
    dst_req->flags = src_req->flags;
    for (trail_idx = 0; trail_idx < FX_REQ_TRAIL_COUNT; trail_idx++)
        dst_req->trail.values[trail_idx] = src_req->trail.values[trail_idx];
}
