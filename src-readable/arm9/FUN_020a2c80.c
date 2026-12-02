// FUN_020a2c80 - readable. matched: src/arm9/FUN_020a2c80.c
/* Check whether a stage laser's animation, trigger flag bit, or active state satisfies the requested condition mode. */
#include <psz_ui_v5.h>

s32 StageLaserObj_CheckCondition(StageLaserObj *laser, s32 cond_mode)
{
    if (cond_mode == 0) {
        if (StageAnim_IsComplete(laser->anim_a))
            return 1;
    } else if (cond_mode == 1) {
        if (StageAnim_IsComplete(laser->anim_b))
            return 1;
    } else if (cond_mode == 2) {
        if (UI_IS_NONZERO(UI_ENUM_BIT(*laser->flag_byte_ptr, STAGE_LASER_BIT_0)))
            return 1;
    } else if (cond_mode == 3) {
        if (UI_IS_NONZERO(UI_ENUM_BIT(*laser->flag_byte_ptr, STAGE_LASER_BIT_1)))
            return 1;
    } else if (cond_mode == 4) {
        if (UI_IS_NONZERO(UI_ENUM_BIT(*laser->flag_byte_ptr, STAGE_LASER_BIT_2)))
            return 1;
    } else if (cond_mode == 5) {
        if (UI_IS_NONZERO(UI_ENUM_BIT(*laser->flag_byte_ptr, STAGE_LASER_BIT_3)))
            return 1;
    } else if (cond_mode == 6) {
        if (laser->laser_flags & STAGE_LASER_FLAG_ACTIVE)
            return 1;
    }
    return 0;
}
