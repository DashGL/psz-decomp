// FUN_020600fc - readable. matched: src/arm9/FUN_020600fc.c
/* Invoke the registered Multiboot parent state callback if non-null. */
#include "psz_nitro_arm_v3.h"

void MBi_InvokeParentStateCallback(s32 child_aid, s32 status, void *cb_arg)
{
    MBCommPStateCallback cb_fn = g_MbParentWork->pstate_callback;
    if (cb_fn)
        cb_fn(child_aid, status, cb_arg);
}
