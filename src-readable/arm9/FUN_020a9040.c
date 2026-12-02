// FUN_020a9040 - readable. matched: src/arm9/FUN_020a9040.c
/* Return the global field timer manager's active flag. */
#include <psz_hud_sys.h>

int FieldTimerMgr_IsActive(void)
{
    return g_FieldTimerState.active_flag;
}
