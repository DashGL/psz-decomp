// FUN_02037924 - readable. matched: src/arm9/FUN_02037924.c
/* Queue the stage state machine's default state (+0x10) as its pending state. */
#include <psz_stage_col.h>

void StageStateMachine_QueueDefault(StageStateMachine *machine)
{
    StageStateMachine_QueueNext(machine, machine->default_state);
}
