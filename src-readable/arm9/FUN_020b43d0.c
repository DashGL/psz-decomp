// FUN_020b43d0 - readable. matched: src/arm9/FUN_020b43d0.c
/* Install the zone manager vtable and release its main effect without freeing the manager. */
#include <psz_ui_v3.h>

ZoneMgrObj *ZoneMgr_Dtor(ZoneMgrObj *mgr)
{
    mgr->vtable = g_ZoneMgrVtable;
    if (mgr->main_effect) {
        ActorEffect_Release(mgr->main_effect);
        mgr->main_effect = 0;
    }
    return mgr;
}
