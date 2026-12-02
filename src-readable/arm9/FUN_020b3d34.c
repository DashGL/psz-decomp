// FUN_020b3d34 - readable. matched: src/arm9/FUN_020b3d34.c
/* Destroy the global ZoneMgrObj via vtable slot 1 and clear the active pointer. */
#include <psz_shop_ui.h>

void ZoneMgr_Destroy(void)
{
    ZoneMgr_SafeVirtualDelete(g_ZoneMgrGlobalWords.active_mgr);
}
