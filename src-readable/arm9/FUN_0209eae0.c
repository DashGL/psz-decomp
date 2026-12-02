// FUN_0209eae0 - readable. matched: src/arm9/FUN_0209eae0.c
/* Copy the world position vector of a WorldFxEntity into out_pos. */
#include <psz_world_fx.h>

void WorldFxObj_GetPosition(VecFx32 *out_pos, WorldFxEntity *fx_obj)
{
    *out_pos = fx_obj->pos;
}
