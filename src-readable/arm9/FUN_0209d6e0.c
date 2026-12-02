// FUN_0209d6e0 - readable. matched: src/arm9/FUN_0209d6e0.c
/* Return the halfword state identifier of a StageSwitchObj. */
#include <psz_world_fx.h>

s32 StageSwitchObj_GetStateId(StageSwitchObj *switch_obj)
{
    return switch_obj->state_id;
}
