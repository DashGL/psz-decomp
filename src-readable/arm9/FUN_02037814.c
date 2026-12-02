// FUN_02037814 - readable. matched: src/arm9/FUN_02037814.c
/* Free a stage state node via the core allocator and return its original pointer. */
#include <psz_stage_col.h>

void *StageStateNode_DeleteSelf(void *state_node)
{
    psz_delete(state_node);
    return state_node;
}
