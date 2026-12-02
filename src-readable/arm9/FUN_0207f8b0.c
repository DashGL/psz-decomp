// FUN_0207f8b0 - readable. matched: src/arm9/FUN_0207f8b0.c
/* Look up the buff/debuff duration for buff_slot using |level| in 1..5. */
#include <psz_status.h>

int StatusTimers_GetBuffDuration(StatusTimers *timers, int buff_slot, int level)
{
    int tbl_col = crt_abs(level) - STATUS_LEVEL_MIN;

    if (tbl_col >= 0 && tbl_col < STATUS_LEVEL_MAX)
        return g_StatusBuffDurationTable[buff_slot][tbl_col];
    return 0;
}
