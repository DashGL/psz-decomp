// FUN_02037880 - readable. matched: src/arm9/FUN_02037880.c
/* Promote the state machine's pending state to active, bind owner/machine backlinks, and invoke on_enter. */
#include <psz_stage_col.h>

void StageStateMachine_CommitNext(StageStateMachine *machine)
{
    StageStateNode *entered;

    machine->active_state = machine->pending_state;
    machine->pending_state = 0;
    machine->active_state->owner = machine->owner;
    machine->active_state->machine = machine;
    entered = machine->active_state;
    entered->vtable->on_enter(entered);
}
