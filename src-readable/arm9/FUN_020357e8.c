// FUN_020357e8 - readable. matched: src/arm9/FUN_020357e8.c
/* Commit the pending state on the host's attached stage state machine. */
#include <psz_stage_col.h>

void StageStateMachine_ActivatePending(StageStateHost *host)
{
    StageStateMachine_CommitNext(host->machine);
}
