// FUN_02099444 - readable. matched: src/arm9/FUN_02099444.c
/* Return the singleton NpcDataMgr instance, creating it lazily if needed. */
#include <psz_net_ext.h>

extern NpcDataMgr *g_NpcDataMgr;

NpcDataMgr *NpcDataMgr_GetInstance(void)
{
    if (!g_NpcDataMgr)
        NpcDataMgr_Create();
    return g_NpcDataMgr;
}
