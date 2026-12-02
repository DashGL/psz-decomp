// FUN_020407b0 - readable. matched: src/arm9/FUN_020407b0.c
/* Store the yaw angle halfword at +0x82 of a stage track group. */
#include <psz_stage_ext.h>

void StageTrackGroup_SetYaw(StageTrackGroup *group, u32 yaw_val)
{
    group->yaw = yaw_val;
}
