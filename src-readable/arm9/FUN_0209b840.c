// FUN_0209b840 - readable. matched: src/arm9/FUN_0209b840.c
/* Return the halfword state identifier of a StageTrapObj. */
#include <psz_world_fx.h>

s32 StageTrapObj_GetStateId(StageTrapObj *trap_obj)
{
    return trap_obj->state_id;
}
