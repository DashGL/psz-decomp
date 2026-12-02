// FUN_0209a458 - readable. matched: src/arm9/FUN_0209a458.c
/* Destruct an embedded stage hit proxy sub-object by unregistering it from the global hit registry. */
#include <psz_ui_v5.h>

StageHitProxy *StageHitProxy_Dtor(StageHitProxy *proxy)
{
    proxy->vtable = g_StageHitProxyVtable;
    StageHitRegistry_Remove(g_StageHitRegistry, proxy->proxy_id);
    return proxy;
}
