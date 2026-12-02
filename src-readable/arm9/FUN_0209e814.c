// FUN_0209e814 - readable. matched: src/arm9/FUN_0209e814.c
/* Evaluate one of six stage switch animation completion conditions by mode index. */
#include <psz_ui_v5.h>

s32 StageSwitchObj_EvalCondition(StageSwitchObj *sw, s32 cond_mode)
{
    if (cond_mode == 0) {
        if (StageAnim_IsComplete(sw->anim_a))
            return 1;
    } else if (cond_mode == 1) {
        if (StageAnim_IsComplete(sw->anim_c))
            return 1;
    } else if (cond_mode == 2) {
        if (!StageAnim_IsComplete(sw->anim_c))
            return 1;
    } else if (cond_mode == 5) {
        if (StageAnim_IsComplete(sw->anim_b))
            return 1;
    } else if (cond_mode == 3) {
        if (StageAnim_IsComplete(sw->anim_d))
            return 1;
    } else if (cond_mode == 4) {
        if (!StageAnim_IsComplete(sw->anim_d))
            return 1;
    }
    return 0;
}
