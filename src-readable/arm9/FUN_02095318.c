// FUN_02095318 - readable. matched: src/arm9/FUN_02095318.c
//
// Sweeps active melee weapon collision contacts up to the equipped weapon's
// multi-target cap, applying chain-bonus damage, hit sparks, hit-counter
// increments, and hit-stop frames.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldActor_SweepMeleeHits(FcMeleeActor *actor, int context)
{
    u32 hit[17];
    FcTechEffectDesc fx_desc;
    FcMeleeItemBuf item;
    u8 info[24], hit_idx;
    int contact_xy[3], damage;
    FcVec3Union hit_pos;
    FcItemKey key;
    int limit, idx, hit_any, attack_id, state, had_bonus, owner, part_id, grant_bonus, target, dealt;

    limit = 1;
    item.bytes[0] = 255;
    item.bytes[1] = 255;
    item.bytes[2] = 255;
    item.bytes[3] = 255;
    for (idx = 0; idx < 3; idx++)
        item.words[idx + 1] = 0;
    if (actor->read_equip_item(&item) == 1) {
        key = item.key;
        if (FC_WeaponGetMultiHitInfo(actor->participant_id, &key, info) == 1)
            limit = info[9];
    }
    if (!actor->col || !actor->col->hit_count)
        return;
    if (limit > actor->col->hit_count)
        limit = actor->col->hit_count;
    hit_idx = 0;
    hit_any = 0;
    for (; hit_idx < limit; hit_idx = FC_AS_U8(hit_idx + 1)) {
        if (FC_WeaponColReadHit(actor->col, hit_idx, hit) != 1 || !(hit[13] & 1))
            continue;
        owner = actor->participant_id;
        attack_id = FC_ActorGetAttackId(actor);
        part_id = hit[12];
        target = hit[16];
        state = actor->action_state;
        had_bonus = FC_ActorHasChainBonus(actor);
        grant_bonus = !had_bonus && state == 12 && FC_CombatCheckChainTarget(owner, target);
        if (grant_bonus)
            FC_ActorStartChainBonus(actor, FC_CombatGetTargetChainKey(target), FC_MeleeBonusDuration);
        else if (!had_bonus)
            FC_ActorClearChainBonus(actor);
        FC_CombatApplyHit(owner, attack_id, target, part_id, &damage);
        dealt = !(damage <= 0);
        if (dealt) {
            if (state == 11)
                FC_CombatNotifyChainHit(owner, target, 1, part_id);
            else if (grant_bonus) {
                FC_ActorConsumeChainBonus(actor);
                FC_CombatNotifyChainHit(owner, target, 2, part_id);
            }
        }
        if (!FC_ActorIdIsEnemy(target)) {
            if (FC_WeaponColGetHitPoint(actor->col, 0, contact_xy)) {
                FC_EffectDescInit(&fx_desc);
                hit_pos.x = contact_xy[0];
                hit_pos.y = 4096;
                hit_pos.z = contact_xy[1];
                FC_EFFECT_SET_POS_U(fx_desc, hit_pos);
                fx_desc.words[17] = 1;
                fx_desc.words[18] = 16;
                fx_desc.words[19] = ~0U;
                fx_desc.f.effect_id = 36;
                fx_desc.f.caster_id = actor->participant_id;
                FC_EffectSpawnDesc(&fx_desc, 0, 0);
            }
            hit_any = 1;
        }
    }
    actor->hit_counter = actor->hit_counter + 1;
    if (hit_any)
        actor->hit_stop_frames = -FC_AS_U16(FC_ActorGetHitStopFrames(actor, item.bytes[1]));
}

#ifdef __cplusplus
}
#endif
