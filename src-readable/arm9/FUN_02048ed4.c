// FUN_02048ed4 - readable. matched: src/arm9/FUN_02048ed4.c
/* Initialize an effect child proxy and retain its child only when the keep flag is set. */
#include <psz_stage_v3.h>

void FxChildProxy_Init(FxChildProxyV3 *proxy, void *req, FxChildSourceReqV3 *source)
{
    AuraFx_InitFromRequestV3(proxy, req, 0);
    proxy->child_node = FxNodeBase_CreateV3(source, 0);
    if (!(source->req_flags & FX_CHILD_REQ_KEEP_BIT))
        proxy->child_node = 0;
}
