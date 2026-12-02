// FUN_020a8fdc - readable. matched: src/arm9/FUN_020a8fdc.c
/* Destroy the global spawn timer manager singleton through its virtual destructor and clear it. */
#include <psz_ui_v2.h>

void SpawnTimerMgr_DestroySingleton(void)
{
    UI_SAFE_DESTROY_VIRTUAL_SINGLETON(g_SpawnTimerMgrSingleton);
}
