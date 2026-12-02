// FUN_02098e24 - readable. matched: src/arm9/FUN_02098e24.c
/* Reset sub-step/timer fields and invoke the active state's on_enter member-function handler. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
extern NpcStateTableEntryCpp g_NpcStateEnterTable[];

void NpcState_Enter(NpcStateObjCpp *state_obj, s32 prev_state, s32 param_val)
{
    state_obj->sub_step = 0;
    MI_CpuFillFast(0, &state_obj->timer_word, 4);
    if (g_NpcStateEnterTable[state_obj->state_id].on_enter)
        (state_obj->*g_NpcStateEnterTable[state_obj->state_id].on_enter)(prev_state, param_val);
}
}
#endif
