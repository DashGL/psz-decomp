// FUN_02034600 - readable. matched: src/arm9/FUN_02034600.c
/* Rebuild the perspective projection and look-at view matrices from the stage camera state. */
#include <psz_game_v6.h>

void StageCamera_ApplyProjection(G6StageCamera *cam)
{
    MTX_PerspectiveW(cam->fovy_sin, cam->fovy_cos, cam->aspect, cam->near_z, cam->far_z,
                     G6_FX32_ONE, G6_AS_MTX44_PTR(g_CameraProjMtx));
    g_CameraDirtyState.dirty_flags &= ~0x50u;
    VecFx32_CopyTo(g_CameraEyeVec, &cam->eye_pos);
    VecFx32_CopyTo(g_CameraUpVec, &cam->up_vec);
    VecFx32_CopyTo(g_CameraTargetVec, &cam->target_pos);
    MTX_LookAt(&cam->eye_pos, &cam->up_vec, &cam->target_pos, G6_AS_MTX43_PTR(g_CameraViewMtx));
    g_CameraDirtyState.dirty_flags &= ~0xe8u;
}
