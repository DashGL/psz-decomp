// FUN_020e859c - readable. matched: src/arm9/FUN_020e859c.c
/* Reset matchmaking evaluation counters and refresh evaluation timestamps. */
#include "psz_upper_v6.h"

void DwcMatch_ResetEvalTimers(s32 keep_start_tick)
{
    if (g_DwcMatchGlobalsAlt.eval_ctrl && g_DwcMatchGlobalsAlt.eval_ctrl->active) {
        g_DwcMatchGlobalsAlt.eval_ctrl->step_count = 0;
        g_DwcMatchGlobalsAlt.eval_ctrl->retry_count = 0;
        g_DwcMatchGlobalsAlt.eval_ctrl->eval_flag = 0;
        g_DwcMatchGlobalsAlt.eval_ctrl->last_tick = Upper6_OsGetTick();
        if (keep_start_tick == 0)
            g_DwcMatchGlobalsAlt.eval_ctrl->start_tick = Upper6_OsGetTick();
    }
}
