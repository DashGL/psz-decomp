// FUN_020b3d04 - readable. matched: src/arm9/FUN_020b3d04.c
/* Return the global active ZoneMgrObj instance pointer. */
#include <psz_shop_ui.h>

ZoneMgrObj *ZoneMgr_GetActive(void)
{
    return g_ZoneMgrGlobalWords.active_mgr;
}
