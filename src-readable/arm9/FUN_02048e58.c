// FUN_02048e58 - readable. matched: src/arm9/FUN_02048e58.c
/* Construct an effect child proxy node with a cleared child pointer. */
#include <psz_stage_v3.h>

FxChildProxyV3 *FxChildProxy_Ctor(FxChildProxyV3 *proxy)
{
    FxNodeBase_CtorV3(proxy);
    STAGE_V3_ASSIGN_VTABLE(proxy->base.vtable, g_FxChildProxyVtableV3);
    proxy->child_node = 0;
    return proxy;
}
