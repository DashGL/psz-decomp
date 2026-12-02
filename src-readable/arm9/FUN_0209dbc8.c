// FUN_0209dbc8 - readable. matched: src/arm9/FUN_0209dbc8.c
/* Return the halfword state identifier of a StageGateObj. */
#include <psz_world_fx.h>

s32 StageGateObj_GetStateId(StageGateObj *gate_obj)
{
    return gate_obj->state_id;
}
