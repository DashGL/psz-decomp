// FUN_0205115c - readable. matched: src/arm9/FUN_0205115c.c
/* Dispatch the current mission state's update member callback and run post-update ticking. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void FieldMissionCtrl_UpdateState(MissionStateReceiver *receiver)
{
    MissionStateFn update_fn = g_MissionStateTable[receiver->state].update;

    if (update_fn)
        (receiver->*update_fn)();
    MissionCtrl_PostUpdate(receiver);
}

#ifdef __cplusplus
}
#endif
