// FUN_02098e9c - readable. matched: src/arm9/FUN_02098e9c.c
/* Invoke the active NPC state's on_exit member-function handler if registered. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
extern NpcStateTableEntryCpp g_NpcStateTable[];

void NpcState_Exit(NpcStateObjCpp *state_obj, s32 next_state)
{
    NpcStateExitFn &exit_fn = g_NpcStateTable[state_obj->state_id].on_exit;

    if (exit_fn)
        (state_obj->*exit_fn)(next_state);
}
}
#endif
