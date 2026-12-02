// FUN_020b3d10 - readable. matched: src/arm9/FUN_020b3d10.c
/* Lazily allocate and construct the singleton ZoneMgrObj in g_ZoneMgrPtrTable. */
#include <psz_shop_ui.h>

void ZoneMgr_Create(void)
{
    if (!g_ZoneMgrPtrTable.active_mgr) {
        ZoneMgrObj *mgr = psz_new(ZONE_MGR_ALLOC_BYTES);

        if (mgr)
            mgr = ZoneMgr_Ctor(mgr);
        g_ZoneMgrPtrTable.active_mgr = mgr;
    }
}
