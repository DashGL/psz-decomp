// FUN_020b5200 - readable. matched: src/arm9/FUN_020b5200.c
/* Dispatch a weapon's special attack effect by category and attack mode, spawning a directional VFX when applicable. */
#include "psz_game_v10.h"

void CombatSpecial_DispatchWeaponEffect(void *ctx, int actor_id, G10ItemRecord *rec, int extra_arg, VecFx32 *input_vec)
{
    VecFx32 origin, forward_off;
    int rot_mtx[9];
    VecFx32 spawn_pos;
    int desc[13];
    u32 item_kind = rec->key.bytes[0];
    G10VfxActor *actor;
    int timing, eff_kind, repeats, duration, chance, desc_type;
    u32 category;
    int divisor, mode, extent;

    category = rec->key.bytes[1];
    actor = G10_ActorLookupById(actor_id);
    if (!actor || item_kind)
        return;
    divisor = actor->attack_divisor;
    mode = rec->words[0] & 15;
    timing = -1;
    vec3_copy(&origin, &actor->pos);
    extent = 0;
    eff_kind = -1;
    repeats = -1;
    duration = -1;
    chance = 100;
    desc_type = 7;
    forward_off.x = 0;
    forward_off.y = 0;
    forward_off.z = 0;
    switch (category) {
    case 0:
        break;
    case 6:
        if (mode == 2)
            G10_ActorApplySpecialStatus(actor_id, 90, 0);
        break;
    case 8:
        switch (mode) {
        case 2:
            G10_WeaponFxCat8Mode2(ctx, actor_id, input_vec, divisor);
            break;
        case 3: {
            VecFx32 off;
            timing = 43;
            eff_kind = 2;
            repeats = 15;
            duration = G10_VFX_EXPIRE_PARAM;
            off.x = 0;
            off.y = 0;
            extent = G10_VFX_FORWARD_OFFSET;
            off.z = extent;
            forward_off = off;
            chance = 25;
            break;
        }
        }
        break;
    case 9:
        switch (mode) {
        case 1: {
            VecFx32 off;
            timing = 63;
            eff_kind = 0;
            repeats = 15;
            duration = G10_VFX_EXPIRE_PARAM;
            off.x = 0;
            off.y = 0;
            extent = G10_VFX_FORWARD_OFFSET;
            off.z = extent;
            forward_off = off;
            chance = 15;
            desc_type = 12;
            break;
        }
        case 3:
            G10_WeaponFxCat9Mode3(ctx, actor_id, divisor);
            break;
        }
        break;
    case 11:
        if (mode == 2)
            G10_WeaponFxCat11Mode2(ctx, actor_id, divisor);
        break;
    case 13:
        switch (mode) {
        case 1:
            G10_WeaponFxCat13Mode1(ctx, actor_id, rec, divisor);
            break;
        case 2:
            G10_WeaponFxCat13Mode2(ctx, actor_id, input_vec, divisor);
            break;
        }
        break;
    case 15:
        switch (mode) {
        case 2:
            G10_WeaponFxCat15Mode2(ctx, actor_id, input_vec, divisor);
            break;
        case 3:
            G10_WeaponFxCat15Mode3(ctx, actor_id, extra_arg, divisor);
            break;
        }
        break;
    case 16:
        switch (mode) {
        case 1:
            break;
        case 2:
            ActorVfx_SpawnTripleBurst(ctx, actor_id, extra_arg, input_vec, divisor);
            break;
        case 3: {
            VecFx32 off;
            timing = 40;
            eff_kind = 3;
            repeats = 15;
            duration = G10_VFX_EXPIRE_PARAM;
            off.x = 0;
            off.y = 0;
            extent = G10_VFX_FORWARD_OFFSET;
            off.z = extent;
            forward_off = off;
            chance = 50;
            break;
        }
        }
        break;
    }
    if (timing < 0)
        return;
    {
        int rate = G10_DivS32Helper(timing << 12, divisor);
        int yaw = actor->yaw;
        void *vfx;
        MTX_Identity33_(rot_mtx);
        G10_MtxRotY33(rot_mtx, G10_SinCosTableDat[2 * (yaw >> 4)], G10_SinCosTableDat[2 * (yaw >> 4) + 1]);
        G10_VecTransformAdd(&spawn_pos, &origin, rot_mtx, &forward_off);
        G10_VfxDescInit(desc);
        desc[0] = actor_id;
        desc[3] = desc_type;
        desc[5] = input_vec->x;
        desc[6] = input_vec->z;
        vfx = G10_VfxSpawnBurst(rate, desc, &spawn_pos, extent);
        if (vfx && eff_kind != -1)
            G10_VfxConfigure(vfx, eff_kind, repeats, duration, chance);
    }
}
