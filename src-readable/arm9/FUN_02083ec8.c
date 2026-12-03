// FUN_02083ec8 - readable. matched: src/arm9/FUN_02083ec8.c
/* Step a cutscene camera's sine-eased interpolation toward an actor's bone-11 forward look target and update matrices. */
#include "psz_game_v9.h"

static inline enum G9BoolEnum g9_gt_fx(s32 a, s32 b)
{
    return G9_ENUM_BOOL(a > b);
}

void CutsceneCam_StepInterp(G9CutsceneCamObj *cam)
{
    MtxFx43 bone_m43;
    VecFx32 fwd_off, interp_pos, interp_tgt, bone_pos;
    VecFx32 pos_end_w, pos_start_w, tgt_end_w, tgt_start_w;
    s32 alpha, beta, unit_one;
    G9CamInterpState *interp = &cam->interp;
    G9CamTargetActor *actor = G9_AS_CAM_TARGET_ACTOR(G9CutsceneCam_GetActor(cam));
    if (!actor)
        return;
    if (!(g_G9CamInterpInitFlags[1] & 1)) {
        g_G9CamInterpStepTbl[0] = G9_CAM_INTERP_FRAMES << FX32_SHIFT;
        g_G9CamInterpInitFlags[1] |= 1;
    }
    if (!(g_G9CamInterpInitFlags[0] & 1)) {
        unit_one = FX32_ONE;
        G9Math_DivFx32Ptr(&g_G9CamInterpStepInv, &unit_one, g_G9CamInterpStepTblAlt);
        g_G9CamInterpInitFlags[0] |= 1;
    }
    interp->progress += g_G9CamInterpStepTbl[2];
    if (g9_gt_fx(interp->progress, FX32_ONE))
        interp->progress = FX32_ONE;
    {
        s32 ease_angle = G9_FX_SCALE_QUARTER(interp->progress);
        alpha = g_G9TrigTable[(ease_angle >> 4) * 2];
        beta = FX32_ONE - alpha;
    }
    G9Model_GetBoneMatrix(G9Actor_GetModelSlot(actor, 0), G9_CAM_INTERP_BONE_ID, &bone_m43, 0);
    vec3_set(&bone_pos, bone_m43.m[3][0], bone_m43.m[3][1], bone_m43.m[3][2]);
    interp->end_target = bone_pos;
    {
        s32 back_yaw = G9_AS_U16(actor->yaw + G9_ANGLE_HALF_TURN);
        s32 trig_idx = (back_yaw >> 4) * 2;
        fwd_off.x = g_G9TrigTable[trig_idx];
        fwd_off.y = 0;
        fwd_off.z = g_G9TrigTable[trig_idx + 1];
    }
    G9Vec3_ScaleInPlace(&fwd_off, G9_CAM_INTERP_TARGET_DIST);
    G9Vec3_AddInPlace(&interp->end_target, &fwd_off);
    interp->end_target.y = (interp->end_target.y * 6) / 10;
    G9Vec3_ScalePtr(&pos_end_w, &alpha, &interp->end_pos);
    G9Vec3_ScalePtr(&pos_start_w, &beta, &interp->start_pos);
    G9Vec3_SubDelta(&interp_pos, &pos_end_w, &pos_start_w);
    G9Vec3_ScalePtr(&tgt_end_w, &alpha, &interp->end_target);
    G9Vec3_ScalePtr(&tgt_start_w, &beta, &interp->start_target);
    G9Vec3_SubDelta(&interp_tgt, &tgt_end_w, &tgt_start_w);
    G9Vec3_Copy(&cam->pos, &interp_pos);
    G9Vec3_Copy(&cam->target, &interp_tgt);
    G9Camera_SetLookTarget(cam, &cam->target);
    G9Camera_UpdateMatrices(cam);
    G9Camera_CommitViewport(cam);
}
