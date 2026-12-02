// FUN_020a8fac - readable. matched: src/arm9/FUN_020a8fac.c
/* Mark the global field timer manager state as dirty. */
#include <psz_hud_sys.h>

void FieldTimerMgr_MarkDirty(void)
{
    g_FieldTimerRaw.dirty_flag = 1;
}
