// FUN_02037968 - readable. matched: src/arm9/FUN_02037968.c
/* Free a stage state machine via the core allocator and return its original pointer. */
#include <psz_stage_col.h>

void *StageStateMachine_DeleteSelf(void *machine)
{
    psz_delete(machine);
    return machine;
}
