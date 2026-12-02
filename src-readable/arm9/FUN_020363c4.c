// FUN_020363c4 - readable. matched: src/arm9/FUN_020363c4.c
/* Apply collider pushout, knockback displacement step, and stagger countdown to a stage actor. */
#include <psz_stage_v5.h>

void StageActor_ApplyKnockbackStepV5(StageActorV5 *actor)
{
    VecFx32 push_vec;
    VecFx32 step_vec;
    VecFx32 sum_vec;

    if (ColliderList_GetPushVecV5(actor, &push_vec)) {
        VecFx32_AddV5(&sum_vec, &actor->pos, &push_vec);
        StageActor_SetPosV5(actor, &sum_vec);
    }
    if (actor->knockback_rem > 0) {
        VecFx32 next_pos;
        s32 lut_idx = actor->knockback_yaw >> STAGE_KNOCKBACK_SHIFT;
        step_vec.x = STAGE_V5_FX_MUL_U32(g_StageSinCosLutV5[2 * lut_idx], STAGE_KNOCKBACK_STEP);
        step_vec.y = 0;
        step_vec.z = STAGE_V5_FX_MUL_U32(g_StageSinCosLutV5[2 * lut_idx + 1], STAGE_KNOCKBACK_STEP);
        VecFx32_AddV5(&next_pos, &actor->pos, &step_vec);
        StageActor_SetPosV5(actor, &next_pos);
        actor->knockback_rem -= STAGE_KNOCKBACK_STEP;
    }
    if (actor->stagger_frames > 0) {
        actor->stagger_frames -= 1;
        StageActor_SetMotionFlagV5(actor, STAGE_ACTOR_MOTION_FLAG_KB);
    } else
        StageActor_ClearMotionFlagV5(actor, STAGE_ACTOR_MOTION_FLAG_KB);
}
