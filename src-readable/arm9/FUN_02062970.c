// FUN_02062970 - readable. matched: src/arm9/FUN_02062970.c
/* Clear Multiboot active flags on shutdown completion and notify the user callback with END. */
#include "psz_nitro_arm_v3.h"

void MBi_OnEndComplete(void *cb_arg)
{
    MBCommCallback cb_fn;
    g_MbCommCommonVol->is_started = 0;
    g_MbCommWmWork->parent_state = 0;
    cb_fn = g_MbCommCommonVol->callback;
    if (cb_fn)
        cb_fn(MB_COMM_PSTATE_END, cb_arg);
}
