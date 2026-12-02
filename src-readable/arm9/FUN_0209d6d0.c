// FUN_0209d6d0 - readable. matched: src/arm9/FUN_0209d6d0.c
/* Copy the world position vector of a StageSwitchObj into out_pos. */
#include <psz_world_fx.h>

void StageSwitchObj_GetPosition(VecFx32 *out_pos, StageSwitchObj *switch_obj)
{
    *out_pos = switch_obj->pos;
}
