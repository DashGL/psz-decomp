// FUN_02080578 - readable. matched: src/arm9/FUN_02080578.c
//
// Constructs a field visual effect sprite/mesh object from config, key,
// orientation, scale, owner slot, and item data, binding its resource model
// and resolving its associated sound effect trigger.

#include "psz_arm9_final_c.h"

void *FxSpriteObj_Init(FcFxSpriteObj *fx, s8 *cfg, FcFxObjKey *key, u16 *angles,
                       s16 *scale, const FcU16Vec3 *other, FC_VOL_INT owner, u8 *item)
{
    u8 res_desc[16];
    FcTripleInt sfx_cfg;
    u8 item_copy[16];
    FcActorTickView *actor;
    u32 flag;
    int play_sfx, owner_id;

    FC_FxSpriteBaseCtor(fx);
    fx->vtable = FC_FxSpriteVtable;
    fx->key_flags = key->flags;
    fx->cfg_b3 = cfg[3];
    fx->cfg_b4 = cfg[4];
    fx->cfg_b7 = cfg[7];
    fx->extra_angles = *other;
    fx->saved_rot_y = 0;
    fx->saved_rot_aux = 0;
    fx->item_b1 = item[1];
    fx->item_b3 = item[3];
    fx->item_b2 = item[2];

    FC_FxSpriteReset(fx);
    FC_FxResDescInit(res_desc);
    FC_EffectDescSetKind(res_desc, key->kind);
    FC_FxSpriteBindModel(fx->model_ctx, res_desc);

    fx->obj_type = 3;
    fx->active = 1;
    owner_id = owner;
    fx->owner_slot = owner_id;

    if (key->use_actor_tick) {
        actor = FC_AS_ACTOR_TICK_VIEW(FC_PlayerGetBySlot(fx->owner_slot));
        if (actor)
            fx->tick_scale = actor->tick_scale;
    }

    if (FC_NOT_ZERO(FC_AS_U8(cfg[2]))) {
        fx->lifetime = (FC_AS_U8(cfg[2]) - FC_AS_U8(cfg[1])) * fx->tick_scale;
        fx->fx_flags |= 2;
    } else
        fx->lifetime = -1;

    flag = FC_NOT_ZERO(fx->key_flags & 0xc0);
    if (flag) {
        flag = FC_NOT_ZERO(fx->key_flags & 0x80);
        if (flag)
            fx->rot_z = FC_RngRandRange(0x10000);
        flag = FC_NOT_ZERO(fx->key_flags & 0x40);
        if (flag)
            fx->rot_y = FC_RngRandRange(0x10000);
        fx->rot_x = 0;
        FC_EffectUpdateAngles(fx);
    } else if (cfg[5]) {
        fx->rot_x = angles[0];
        fx->rot_z = angles[2];
        fx->rot_y = angles[1];
        FC_EffectUpdateAngles(fx);
    }

    fx->saved_rot_y = fx->rot_y;
    {
        VecFx32 *sc = &fx->scale;
        sc->x = scale[0];
        sc->y = scale[1];
        sc->z = scale[2];
    }
    fx->fx_flags |= 1;
    fx->fx_flags |= 0x01000000;

    play_sfx = 1;
    if (key->kind == 0x70 || key->kind == 0x77)
        play_sfx = 0;
    if (play_sfx) {
        int sfx_a, sfx_b, sfx_c;
        sfx_cfg = FC_FxDefaultSfxTriple;
        item_copy[0] = 0;
        item_copy[1] = item[1];
        item_copy[3] = item[3];
        item_copy[2] = item[2];
        FC_FxResolveSfx(&sfx_cfg, owner_id, item_copy, 0);
        sfx_a = sfx_cfg.a;
        sfx_b = sfx_cfg.c;
        sfx_c = FC_FxGetSfxChannel(owner_id);
        if (key->kind == 0x59 || key->kind == 0x7d) {
            sfx_a = 4;
            sfx_b = 0;
            sfx_c = -1;
        } else if (key->kind == 0x74) {
            sfx_a = 1;
            sfx_b = 0x19;
            sfx_c = -1;
        }
        fx->sfx_a = sfx_a;
        fx->sfx_b = sfx_b;
        fx->sfx_c = sfx_c;
        fx->fx_flags |= 0x08000000;
    }
    return fx;
}
