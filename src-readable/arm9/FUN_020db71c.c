// FUN_020db71c - readable. matched: src/arm9/FUN_020db71c.c
/* Step the DWC AC teardown state machine across WCM shutdown, netcheck abort, and disconnect. */
#include "psz_upper_v8.h"

s32 DwcAc_StepCleanup(u8 *state_ptr)
{
    u8 cur_state = *state_ptr;
    if (cur_state <= 0xa) {
        s32 step_res = DwcAc_StepWcmShutdown();
        if (step_res == 1) {
            *state_ptr = 0;
            return 1;
        }
        if (step_res == -1) {
            *state_ptr = 0x12;
            return 1;
        }
    } else if (cur_state == 0xe) {
        DwcNetcheck_Abort();
        DwcNetcheck_Cleanup();
        *state_ptr = 0xc;
    } else if (cur_state < 0x12) {
        if (DwcAc_StepDisconnect(cur_state) == 1)
            *state_ptr = 0xa;
    }
    return 0;
}
