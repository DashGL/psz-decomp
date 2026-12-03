// FUN_0203b9b0 - readable. matched: src/arm9/FUN_0203b9b0.c
/* Update or clear one of two status buff slots on an actor and spawn buff aura effect 29 when visible. */
#include "psz_game_v9.h"

s32 Player_SetBuffSlot(G9BuffOwnerActor *actor, s32 slot_type, s32 level, s32 duration)
{
    if (slot_type >= 0 && slot_type < G9_BUFF_SLOT_COUNT) {
        if (level > 0 && level <= G9_BUFF_LEVEL_MAX) {
            if (duration > 0) {
                G9StatusRecord status_rec;
                G9StatusBuf_Read(actor->status_ctx, &status_rec);
                status_rec.slots[slot_type].level = G9_AS_U8(level);
                status_rec.slots[slot_type].duration = duration;
                G9StatusBuf_Write(actor->status_ctx, &status_rec);
                if (G9Actor_IsVisible(actor->actor_id)) {
                    G9EffectSpawnDesc fx_desc;
                    VecFx32 spawn_pos;
                    s32 variant_flag;
                    G9EffectParam_Init(&fx_desc);
                    vec3_copy(&spawn_pos, &actor->pos);
                    fx_desc.pos = spawn_pos;
                    fx_desc.yaw = actor->facing_yaw;
                    fx_desc.owner_id = actor->actor_id;
                    fx_desc.effect_kind = G9_EFFECT_KIND_BUFF_AURA;
                    variant_flag = 0;
                    if (slot_type == 1)
                        variant_flag = 1;
                    G9Effect_Spawn(&fx_desc, level, variant_flag);
                }
                return 1;
            }
        } else {
            G9StatusBuf_ClearSlot(actor->status_ctx, slot_type);
            return 1;
        }
    }
    return 0;
}
