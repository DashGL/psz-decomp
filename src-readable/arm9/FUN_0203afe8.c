// FUN_0203afe8 - readable. matched: src/arm9/FUN_0203afe8.c
/* Trigger step sound effects when the player's animation frame crosses either configured footstep frame. */
#include <psz_stage_v4.h>

void PlayerActor_StepFootstepSfx(PlayerActorV4 *actor, u32 sfx_arg)
{
    PlayerPAAnimEntryV4 *pa_entry = PlayerBase_GetPAAnimEntryV4(actor, actor->pa_anim_id);
    if (pa_entry) {
        void *model = actor->model_obj;
        if (model && pa_entry->step_frame_a && pa_entry->step_frame_b) {
            s32 frame_fx = Model3D_GetAnimLengthV4(model, 0);
            if (!frame_fx) {
                actor->step_flag_a = 1;
                actor->step_flag_b = 1;
            }
            if (frame_fx >= STAGE_V4_FRAME_TO_FX32(pa_entry->step_frame_a) && actor->step_flag_a == 1) {
                PlayerActor_TriggerStepSfxV4(actor, sfx_arg);
                actor->step_flag_a = 0;
            }
            if (frame_fx >= STAGE_V4_FRAME_TO_FX32(pa_entry->step_frame_b) && actor->step_flag_b == 1) {
                PlayerActor_TriggerStepSfxV4(actor, sfx_arg);
                actor->step_flag_b = 0;
            }
        }
    }
}
