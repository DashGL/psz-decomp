// FUN_020a09e8 - readable. matched: src/arm9/FUN_020a09e8.c
/* Store the 16-bit yaw orientation on a stage anchor object. */
#include <psz_hud_sys.h>

void StageAnchorObj_SetYaw(StageAnchorObj *anchor_obj, u32 yaw_val)
{
    anchor_obj->anchor_yaw = yaw_val;
}
