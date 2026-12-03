// FUN_020b18c0 - readable. matched: src/arm9/FUN_020b18c0.c
/* Update a spinning Photon Blast attack's curved path, joint-4 trail VFX, periodic SFX, and completion area hit. */
#include "psz_game_v10.h"

void PhotonBlast_UpdateSpinAttack(G10PhotonBlast *pb)
{
    VecFx32 saved_pos;
    int joint_mtx[12], basis_mtx[9], power_amt;
    VecFx32 joint_pos, copy_pos, sfx_pos;
    int sin_idx = (pb->yaw >> 4) * 2;
    s16 screen_xy[2];
    G10VfxActor *owner_actor;
    G10PbAttachedVfx *vfx;

    pb->pos.x += (G10_SinCosTable[sin_idx] * (pb->move_speed >> 1)) >> 12;
    pb->pos.z += (G10_SinCosTable[sin_idx + 1] * (pb->move_speed >> 1)) >> 12;
    if (G10_AS_INT(pb->frame_timer) < G10_PbSpinParams[3]) {
        pb->yaw -= pb->pitch;
        pb->pitch -= 16;
    } else if (pb->frame_timer < pb->max_lifetime)
        pb->yaw += G10_PbSpinParams[1];
    else {
        if (G10_ActorGetPartyRole(pb->owner_id) == 1 || G10_ActorGetPartyRole(pb->owner_id) == 3) {
            owner_actor = G10_ActorFindPlayerById(pb->owner_id);
            if (owner_actor) {
                int actor_sin_idx;
                power_amt = G10_ActorGetRaceClass(owner_actor) * 3;
                G10_PbApplySpinBuff(pb, pb->owner_id, power_amt);
                saved_pos = owner_actor->pos;
                actor_sin_idx = (owner_actor->yaw >> 4) * 2;
                G10_ActorSetWorldPos(owner_actor, saved_pos.x + ((G10_SinCosTable[actor_sin_idx] * 5 << 12) >> 12), 0,
                    saved_pos.z + ((G10_SinCosTable[actor_sin_idx + 1] * 5 << 12) >> 12));
                G10_ActorApplyAreaEffect(pb->owner_id, 0, -power_amt, 5 << 12);
                G10_ActorApplyAreaEffect(pb->owner_id, 1, -power_amt, 5 << 12);
                G10_ActorSetWorldPos(owner_actor, saved_pos.x, saved_pos.y, saved_pos.z);
            }
        }
        pb->pb_state = 4;
        G10_PbModelStopAnim(pb->model);
        G10_PbSpawnVfx(pb, 0x7a, &pb->joint_pos, G10_PB_SCALE_ONE);
    }
    if (G10_ModelGetJointTransform(pb->model, 4, joint_mtx, basis_mtx) == 1) {
        joint_pos.x = joint_mtx[9];
        joint_pos.y = joint_mtx[10];
        joint_pos.z = joint_mtx[11];
        if (!pb->vfx_4) {
            pb->vfx_4 = G10_PbSpawnVfx(pb, 0x8f, &joint_pos, G10_PB_SCALE_ONE);
            vfx = pb->vfx_4;
            if (vfx)
                G10_VfxSetEndCallback(vfx, G10_PbVfxOnEndCb, pb, 2);
        } else {
            vec3_copy(&copy_pos, &joint_pos);
            pb->vfx_4->pos = copy_pos;
        }
    }
    if (pb->frame_timer % 20 == 0) {
        vec3_copy(&sfx_pos, &pb->pos);
        G10_WorldToScreen2D(screen_xy, G10_ScreenMgrGetInstance(), &sfx_pos, 0);
        G10_SfxPlayAtScreen(0x3c, 1, screen_xy[0], screen_xy[1], pb->owner_id);
    }
    ++pb->frame_timer;
}
