// FUN_020600b0 - readable. matched: src/arm9/FUN_020600b0.c
/* Record a child's new Multiboot parent-side state (when AID is valid) and fire the state callback. */
#include "psz_nitro_arm_v3.h"

void MBi_ChangeParentState(s32 child_aid, s32 new_state, void *cb_arg)
{
    if (MBi_IsValidAid(child_aid))
        g_MbParentWorkD->child_state[child_aid - 1] = new_state;
    MBi_InvokeParentStateCallback(child_aid, new_state, cb_arg);
}
