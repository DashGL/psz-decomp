// FUN_0209a434 - readable. matched: src/arm9/FUN_0209a434.c
/* Unregister the stage hit proxy from the global registry and free its object storage. */
#include <psz_ui_v5.h>

StageHitProxy *StageHitProxy_Delete(StageHitProxy *proxy)
{
    proxy->vtable = g_StageHitProxyVtable;
    StageHitRegistry_Remove(g_StageHitRegistry, proxy->proxy_id);
    psz_delete(proxy);
    return proxy;
}
