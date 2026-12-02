// FUN_020a37dc - readable. matched: src/arm9/FUN_020a37dc.c
/* Return the 16-bit yaw orientation of a type-B stage switch object. */
#include <psz_hud_sys.h>

int StageSwitchB_GetYaw(const StageSpatialObj *sw_obj)
{
    return sw_obj->yaw;
}
