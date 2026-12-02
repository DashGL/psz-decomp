// FUN_020b43f0 - readable. matched: src/arm9/FUN_020b43f0.c
/* Install the zone manager vtable, release its main effect, and free the manager allocation. */
#include <psz_ui_v3.h>

ZoneMgrObj *ZoneMgr_Delete(ZoneMgrObj *mgr)
{
    mgr->vtable = g_ZoneMgrVtable;
    if (mgr->main_effect) {
        ActorEffect_Release(mgr->main_effect);
        mgr->main_effect = 0;
    }
    psz_delete(mgr);
    return mgr;
}
