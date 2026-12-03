// FUN_020b5940 - readable. matched: src/arm9/FUN_020b5940.c
/* Trigger an actor animation slot and spawn a 3-shot forward-offset VFX burst scaled by divisor. */
#include "psz_game_v10.h"

void ActorVfx_SpawnTripleBurst(void *caller, int actor_id, int anim_param, const VecFx32 *input_vec, int divisor)
{
    G10VfxActor *actor = G10_ActorLookupById(actor_id);
    G10VfxActorSub *sub;
    VecFx32 origin, forward_off;
    int rot_mtx[9];

    if (!actor)
        return;
    sub = actor->sub;
    if (sub && sub->anim_ctrl)
        G10_ActorAnimTrigger(sub->anim_ctrl, 7, anim_param, 1);
    if (!G10_ActorIsValidForVfx(actor_id))
        return;
    vec3_copy(&origin, &actor->pos);
    forward_off.x = 0;
    forward_off.y = 0;
    forward_off.z = G10_VFX_FORWARD_OFFSET;
    {
        VecFx32 spawn_pos;
        int desc[13];
        VecFx32 speeds;
        int yaw, idx;
        yaw = actor->yaw;
        MTX_Identity33_(rot_mtx);
        G10_MtxRotY33(rot_mtx, G10_SinCosTable[2 * (yaw >> 4)], G10_SinCosTable[2 * (yaw >> 4) + 1]);
        G10_VecTransformAdd(&spawn_pos, &origin, rot_mtx, &forward_off);
        G10_VfxDescInit(desc);
        desc[0] = actor_id;
        desc[5] = input_vec->x;
        desc[6] = input_vec->z;
        speeds = G10_BurstSpeedTable;
        for (idx = 0; idx < G10_VFX_BURST_COUNT; idx++) {
            void *vfx;
            desc[3] = idx + G10_VFX_DESC_BASE_ID;
            vfx = G10_VfxSpawnBurst(G10_VEC_COMP_AT(speeds, idx) * G10_VFX_FX32_ONE / divisor, desc, &spawn_pos, G10_VFX_FORWARD_OFFSET);
            if (vfx)
                G10_VfxConfigure(vfx, 2, 15, G10_VFX_EXPIRE_PARAM, 15);
        }
    }
}
