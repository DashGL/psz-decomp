// FUN_02072f3c - readable. matched: src/arm9/FUN_02072f3c.c
/* Clear network session flags, reset its embedded sub-info structure, and zero trailing counters. */
#include <psz_gameplay_v3.h>

void NetSessionData_Reset(NetSessionData *data)
{
    data->flags[0] = 0;
    data->flags[1] = 0;
    data->flags[2] = 0;
    data->flags[3] = 0;
    Gp3_NetSessionSubReset(data->sub_info);
    data->stat_a = 0;
    data->stat_b = 0;
    data->stat_c = 0;
}
