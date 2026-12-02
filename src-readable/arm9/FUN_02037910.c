// FUN_02037910 - readable. matched: src/arm9/FUN_02037910.c
/* Queue next_state as the stage state machine's pending state when not locked by flag bit 0. */
#include <psz_stage_col.h>

void StageStateMachine_QueueNext(StageStateMachine *machine, StageStateNode *next_state)
{
    u32 is_locked = STAGE_BOOL(machine->flags & STAGE_CTRL_FLAG_LOCKED);
    if (!is_locked)
        machine->pending_state = next_state;
}
