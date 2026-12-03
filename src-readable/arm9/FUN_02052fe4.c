// FUN_02052fe4 - readable. matched: src/arm9/FUN_02052fe4.c
/* Verify that Wireless Manager is initialized and its current state matches one of the arguments. */
#include "psz_nitro_arm_v5.h"

s32 WMi_CheckStateEx(u32 state_count, ...)
{
    s32 init_err = WMi_CheckInitialized();
    N5VaList args_ptr;
    u16 cur_state;
    s32 err_code;
    if (init_err)
        return init_err;
    DC_InvalidateRange(g_WmGlobal.arm9_work->status, 2);
    cur_state = g_WmGlobal.arm9_work->status->state;
    args_ptr = N5_VA_START(state_count);
    err_code = WM_ERRCODE_ILLEGAL_STATE;
    while (state_count) {
        if (N5_VA_ARG(args_ptr, u32) == cur_state)
            err_code = WM_ERRCODE_SUCCESS;
        state_count--;
    }
    return err_code;
}
