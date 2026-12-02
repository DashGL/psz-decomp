// FUN_020a418c - readable. matched: src/arm9/FUN_020a418c.c
/* Copy the 3D world position from a stage gate object. */
#include <psz_hud_sys.h>

void StageGateObj_GetPos(VecFx32 *out_pos, const StageSpatialObj *gate_obj)
{
    *out_pos = gate_obj->position;
}
