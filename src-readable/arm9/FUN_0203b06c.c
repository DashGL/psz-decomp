// FUN_0203b06c - readable. matched: src/arm9/FUN_0203b06c.c
/* Spawn footstep visual effects at the player's position when animation frames cross either threshold. */
#include <psz_stage_v4.h>

void PlayerActor_StepFootstepFx(PlayerActorV4 *actor)
{
    PlayerPAAnimEntryV4 *pa_entry = PlayerBase_GetPAAnimEntryV4(actor, actor->pa_anim_id);
    if (pa_entry && actor->model_obj && PartyMgr_GetSlotByPlayerIdV4(actor->actor_id)
        && pa_entry->step_frame_a && pa_entry->step_frame_b) {
        s32 frame_fx = Model3D_GetAnimLengthV4(actor->model_obj, 0);
        if (!frame_fx) {
            actor->step_flag_a = 1;
            actor->step_flag_b = 1;
        }
        if (frame_fx >= STAGE_V4_FRAME_TO_FX32(pa_entry->step_frame_a) && actor->step_flag_a == 1) {
            PlayerActor_SpawnStepFxV4(actor, 0, &actor->pos);
            actor->step_flag_a = 0;
        }
        if (frame_fx >= STAGE_V4_FRAME_TO_FX32(pa_entry->step_frame_b) && actor->step_flag_b == 1) {
            PlayerActor_SpawnStepFxV4(actor, 0, &actor->pos);
            actor->step_flag_b = 0;
        }
    }
}
