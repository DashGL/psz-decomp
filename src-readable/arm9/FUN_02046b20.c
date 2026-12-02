// FUN_02046b20 - readable. matched: src/arm9/FUN_02046b20.c
/* Detach and free an active blend animation object and restore normal playback speed. */
#include <psz_stage_v2.h>

void ModelAnimCtrl_DetachBlend(ModelAnimCtrl *ctrl)
{
    if (ctrl->flags & MODEL_ANIM_FLAG_BLEND) {
        void *blend = ctrl->slot->blend_obj;
        if (blend) {
            ModelRender_UnbindAnim(ctrl->render_obj, blend);
            psz_delete_array(blend);
            ctrl->flags &= ~MODEL_ANIM_FLAG_BLEND;
            ctrl->slot->speed = FX32_ONE;
        }
    }
}
