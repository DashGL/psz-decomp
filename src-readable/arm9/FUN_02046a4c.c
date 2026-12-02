// FUN_02046a4c - readable. matched: src/arm9/FUN_02046a4c.c
/* Stop and unbind an active primary model animation, resetting its playback timers. */
#include <psz_stage_v2.h>

s32 ModelAnimCtrl_StopPrimary(ModelAnimCtrl *ctrl)
{
    if (ctrl->flags & MODEL_ANIM_FLAG_PRIMARY) {
        ModelRender_UnbindAnim(ctrl->render_obj, ctrl->slot);
        ctrl->timer_a = 0;
        ctrl->timer_b = 0;
        ctrl->flags &= ~MODEL_ANIM_FLAG_PRIMARY;
        return 1;
    }
    return 0;
}
