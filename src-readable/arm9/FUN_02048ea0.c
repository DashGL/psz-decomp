// FUN_02048ea0 - readable. matched: src/arm9/FUN_02048ea0.c
/* Release the owned child effect node, destroy the proxy, and free its memory. */
#include <psz_stage_v3.h>

FxChildProxyV3 *FxChildProxy_Delete(FxChildProxyV3 *proxy)
{
    STAGE_V3_ASSIGN_VTABLE(proxy->base.vtable, g_FxChildProxyVtableV3);
    if (proxy->child_node) {
        AuraFx_ReleaseNodeV3(proxy->child_node);
        proxy->child_node = 0;
    }
    AuraFxBase_Dtor(&proxy->base);
    psz_delete(proxy);
    return proxy;
}
