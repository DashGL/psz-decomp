// FUN_020a30fc - readable. matched: src/arm9/FUN_020a30fc.c
/* Return the 16-bit yaw orientation of a type-A stage switch object. */
#include <psz_hud_sys.h>

int StageSwitchA_GetYaw(const StageSpatialObj *sw_obj)
{
    return sw_obj->yaw;
}
