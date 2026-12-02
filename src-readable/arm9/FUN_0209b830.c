// FUN_0209b830 - readable. matched: src/arm9/FUN_0209b830.c
/* Copy the world position vector of a StageTrapObj into out_pos. */
#include <psz_world_fx.h>

void StageTrapObj_GetPosition(VecFx32 *out_pos, StageTrapObj *trap_obj)
{
    *out_pos = trap_obj->pos;
}
