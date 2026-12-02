// FUN_020b43b0 - readable. matched: src/arm9/FUN_020b43b0.c
/* Construct a ZoneMgrObj, bind g_ZoneMgrVtable, and register it in g_ZoneMgrState. */
#include <psz_shop_ui.h>

ZoneMgrObj *ZoneMgr_Ctor(ZoneMgrObj *mgr)
{
    mgr->vtable = &g_ZoneMgrVtable;
    mgr->tag = ZONE_MGR_TAG_NONE;
    mgr->state_b = -1;
    mgr->state_a = 0;
    g_ZoneMgrState.active_mgr = mgr;
    return mgr;
}
