// FUN_02072fc0 - readable. matched: src/arm9/FUN_02072fc0.c
/* Release network session sub-views and destroy the global session cache if allocated. */
#include <psz_gameplay_v3.h>

void NetSession_DestroyGlobal(void)
{
    NetSessionCache *cache;
    Gp3_NetSessionReleaseViews();
    cache = g_NetSession.cache;
    GP3_SAFE_DELETE_NESTED(cache,
                           NetSessionCache_Reset(cache); psz_delete(cache),
                           g_NetSession.cache = 0);
}
