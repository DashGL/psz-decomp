// FUN_0209a414 - readable. matched: src/arm9/FUN_0209a414.c
/* Restore the stage hit proxy vtable and unregister the proxy identifier from the global registry. */
#include <psz_ui_v5.h>

StageHitProxy *StageHitProxy_DtorBase(StageHitProxy *proxy)
{
    proxy->vtable = g_StageHitProxyVtable;
    StageHitRegistry_Remove(g_StageHitRegistry, proxy->proxy_id);
    return proxy;
}
