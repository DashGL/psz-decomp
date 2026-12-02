// FUN_0204b050 - readable. matched: src/arm9/FUN_0204b050.c
/* Copy an effect request prefix (two header halfwords plus five trailing halfwords) via struct copy. */
#include <psz_stage_ext.h>

FxReqPrefix *FxReq_CopyPrefixStruct(FxReqPrefix *dst_req, const FxReqPrefix *src_req)
{
    dst_req->kind = src_req->kind;
    dst_req->flags = src_req->flags;
    dst_req->trail = src_req->trail;
    return dst_req;
}
