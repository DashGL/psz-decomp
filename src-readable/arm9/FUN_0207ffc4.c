// FUN_0207ffc4 - readable. matched: src/arm9/FUN_0207ffc4.c
/* Switch the stage action state to 3 when arg->mode is zero, otherwise 0. */
#include <psz_status.h>

void StageAction_SetStateFromArg(void *actor, const StageActionArg *arg)
{
    if (arg->mode == 0)
        StageAction_SetState(actor, STAGE_ACTION_STATE_ACTIVE, 0);
    else
        StageAction_SetState(actor, STAGE_ACTION_STATE_IDLE, 0);
}
