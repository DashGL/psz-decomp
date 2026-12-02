// FUN_0209dbb8 - readable. matched: src/arm9/FUN_0209dbb8.c
/* Copy the world position vector of a StageGateObj into out_pos. */
#include <psz_world_fx.h>

void StageGateObj_GetPosition(VecFx32 *out_pos, StageGateObj *gate_obj)
{
    *out_pos = gate_obj->pos;
}
