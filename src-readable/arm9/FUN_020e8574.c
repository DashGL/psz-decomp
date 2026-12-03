// FUN_020e8574 - readable. matched: src/arm9/FUN_020e8574.c
/* Clear the matchmaking command retry flag and record the current 64-bit OS tick. */
#include "psz_upper_v4.h"

void DwcMatch_ResetCommandTimeout(void)
{
    DwcMatchCtrl *ctrl;
    u64 tick;
    Upper4_DwcMatch_GetCtrl()->cmd_retry_flag = 0;
    ctrl = Upper4_DwcMatch_GetCtrl();
    tick = Upper4_OsGetTick();
    ctrl->cmd_tick_lo = UPPER4_TO_U32(tick);
    ctrl->cmd_tick_hi = UPPER4_TO_U32(tick >> 32);
}
