// FUN_020a419c - readable. matched: src/arm9/FUN_020a419c.c
/* Return the 16-bit yaw orientation of a stage gate object. */
#include <psz_hud_sys.h>

int StageGateObj_GetYaw(const StageSpatialObj *gate_obj)
{
    return gate_obj->yaw;
}
