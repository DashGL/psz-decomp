// FUN_020a30ec - readable. matched: src/arm9/FUN_020a30ec.c
/* Copy the 3D world position from a type-A stage switch object. */
#include <psz_hud_sys.h>

void StageSwitchA_GetPos(VecFx32 *out_pos, const StageSpatialObj *sw_obj)
{
    *out_pos = sw_obj->position;
}
