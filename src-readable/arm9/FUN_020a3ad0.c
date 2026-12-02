// FUN_020a3ad0 - readable. matched: src/arm9/FUN_020a3ad0.c
/* Copy the 3D world position from a stage door object. */
#include <psz_hud_sys.h>

void StageDoorObj_GetPos(VecFx32 *out_pos, const StageSpatialObj *door_obj)
{
    *out_pos = door_obj->position;
}
