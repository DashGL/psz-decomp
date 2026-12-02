// FUN_020a8fb8 - readable. matched: src/arm9/FUN_020a8fb8.c
/* Allocate and construct the global spawn timer manager singleton if not yet created. */
#include <psz_ui_v2.h>

void SpawnTimerMgr_CreateSingleton(void)
{
    if (!g_SpawnTimerMgrSingleton) {
        UiVtableObj *timer_mgr = psz_new(SPAWN_TIMER_MGR_BYTES);

        if (timer_mgr)
            timer_mgr = SpawnTimerMgr_Ctor(timer_mgr);
        g_SpawnTimerMgrSingleton = timer_mgr;
    }
}
