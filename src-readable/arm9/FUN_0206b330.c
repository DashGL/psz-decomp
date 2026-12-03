// FUN_0206b330 - readable. matched: src/arm9/FUN_0206b330.c
/* Clear the PM busy flag and dispatch the pending asynchronous command completion callback. */
#include <psz_nitro_arm_v2.h>

void PMi_ExecuteCommandCallback(u32 result)
{
    PMCallback cb_fn = g_PMWork.callback;
    void *cb_arg = g_PMWork.callback_arg;

    if (g_PMWork.lock_busy)
        g_PMWork.lock_busy = 0;

    if (cb_fn) {
        g_PMWork.callback = 0;
        cb_fn(result, cb_arg);
    }
}
