// FUN_020a37cc - readable. matched: src/arm9/FUN_020a37cc.c
/* Copy the 3D world position from a type-B stage switch object. */
#include <psz_hud_sys.h>

void StageSwitchB_GetPos(VecFx32 *out_pos, const StageSpatialObj *sw_obj)
{
    *out_pos = sw_obj->position;
}
