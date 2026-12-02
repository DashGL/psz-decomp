// FUN_0209a3d4 - readable. matched: src/arm9/FUN_0209a3d4.c
/* Construct a stage hit proxy, initialize its identifiers, and register it with the global hit registry. */
#include <psz_ui_v5.h>

StageHitProxy *StageHitProxy_Ctor(StageHitProxy *proxy, u32 proxy_id)
{
    StageHitProxyBase_Init(proxy);
    proxy->vtable = g_StageHitProxyVtable;
    proxy->proxy_id = proxy_id;
    proxy->sub_a = STAGE_HIT_PROXY_NONE;
    proxy->sub_b = STAGE_HIT_PROXY_NONE;
    proxy->state_val = 0;
    proxy->owner_id = STAGE_HIT_PROXY_NONE;
    proxy->flags |= STAGE_HIT_PROXY_FLAG_REG;
    StageHitRegistry_Add(g_StageHitRegistry, proxy->proxy_id, proxy);
    return proxy;
}
