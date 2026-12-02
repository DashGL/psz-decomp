// FUN_02098e68 - readable. matched: src/arm9/FUN_02098e68.c
/* Invoke the active NPC state's on_update member-function handler if registered. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
extern NpcStateTableEntryCpp g_NpcStateTable[];

void NpcState_Update(NpcStateObjCpp *state_obj)
{
    NpcStateUpdateFn &update_fn = g_NpcStateTable[state_obj->state_id].on_update;

    if (update_fn)
        (state_obj->*update_fn)();
}
}
#endif
