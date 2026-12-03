// FUN_020b15bc - readable. matched: src/arm9/FUN_020b15bc.c
/* Advance a Photon Blast's position, sync two joint-attached VFX (joints 0 and 6), play start SFX, and expire on timeout. */
#include "psz_game_v10.h"

void PhotonBlast_UpdateJointEffects(G10PhotonBlast *pb)
{
    VecFx32 joint_pt;
    int transform[12];
    G10Mat3x3 rot_mtx;

    if (!pb->model)
        return;
    {
        VecFx32 spawn_0, spawn_6, sfx_pos;
        s16 screen_xy[2];
        int sin_idx = pb->yaw >> 4;

        pb->pos.x += (G10_SinCosTable[sin_idx * 2] * pb->move_speed) >> 12;
        pb->pos.z += (G10_SinCosTable[sin_idx * 2 + 1] * pb->move_speed) >> 12;
        vec3_copy(&joint_pt, &pb->pos);
        G10_ModelGetJointTransform(pb->model, 0, transform, &rot_mtx);
        joint_pt.x = transform[9];
        joint_pt.y = 0;
        joint_pt.z = transform[11];
        if (pb->vfx_0) {
            pb->vfx_0->pos = joint_pt;
            pb->vfx_0->rot = rot_mtx;
        } else {
            spawn_0.x = transform[9];
            spawn_0.y = transform[10];
            spawn_0.z = transform[11];
            pb->vfx_0 = G10_PbSpawnVfx(pb, 0x83, &spawn_0, G10_PB_SCALE_ONE);
            if (pb->vfx_0) {
                pb->vfx_0->lifetime = G10_PB_VFX_DURATION;
                G10_VfxSetEndCallback(pb->vfx_0, G10_PbVfxOnEndCb, pb, 0);
            }
        }
        G10_ModelGetJointTransform(pb->model, 6, transform, &rot_mtx);
        joint_pt.x = transform[9];
        joint_pt.y = transform[10];
        joint_pt.z = transform[11];
        if (pb->vfx_6) {
            pb->vfx_6->pos = joint_pt;
            pb->vfx_6->rot = rot_mtx;
        } else {
            spawn_6.x = transform[9];
            spawn_6.y = transform[10];
            spawn_6.z = transform[11];
            pb->vfx_6 = G10_PbSpawnVfx(pb, 0x48, &spawn_6, G10_PB_SCALE_ONE);
            if (pb->vfx_6) {
                pb->vfx_6->lifetime = G10_PB_VFX_DURATION;
                G10_VfxSetEndCallback(pb->vfx_6, G10_PbVfxOnEndCb, pb, 1);
            }
        }
        if (pb->frame_timer > pb->max_lifetime) {
            pb->pb_state = 4;
            G10_PbModelStopAnim(pb->model);
            G10_PbSpawnVfx(pb, 0x7a, &pb->joint_pos, G10_PB_SCALE_ONE);
            if (pb->vfx_6) {
                G10_VfxStop(pb->vfx_6);
                pb->vfx_6 = 0;
            }
            if (pb->vfx_0) {
                G10_VfxStop(pb->vfx_0);
                pb->vfx_0 = 0;
            }
        }
        G10_PbUpdateCollision(pb, &pb->joint_pos);
        if (!pb->frame_timer) {
            vec3_copy(&sfx_pos, &pb->pos);
            G10_WorldToScreen2D(screen_xy, G10_ScreenMgrGetInstance(), &sfx_pos, 0);
            G10_SfxPlayAtScreen(0x3a, 2, screen_xy[0], screen_xy[1], pb->owner_id);
        }
        ++pb->frame_timer;
    }
}
