// FUN_02051314 - readable. matched: src/arm9/FUN_02051314.c
/* Dispatch the current mission state's exit member callback and reset the state index to zero. */
#include <psz_gameplay_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void FieldMissionCtrl_ExitState(MissionStateReceiver *receiver)
{
    MissionStateFn exit_fn = g_MissionStateTable[receiver->state].exit;

    if (exit_fn)
        (receiver->*exit_fn)();
    receiver->state = 0;
}

#ifdef __cplusplus
}
#endif
