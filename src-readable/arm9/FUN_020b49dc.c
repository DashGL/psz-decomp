// FUN_020b49dc - readable. matched: src/arm9/FUN_020b49dc.c
/* Resolve an actor's equipped weapon record, check special combo classes, and dispatch the combat attack event. */
#include "psz_game_v10.h"

void CombatAction_TriggerAttack(int actor_id, int mode, int attack_arg, int combo_arg)
{
    G10ItemRecord weapon_rec;
    VecFx32 attack_vec;
    G10ItemKey key_a, key_b, key_c;
    G10VfxActor *actor = G10_ActorLookupById(actor_id);
    G10VfxActorSub *sub = 0;
    int attack_kind, is_special, match_first, match_second;

    if (actor)
        sub = actor->sub;
    if (!actor || !sub)
        return;
    G10_ActorGetWeaponRecord(sub, &weapon_rec);
    attack_kind = G10_CombatResolveAttackKind(G10_CombatMgrGetInstance(), actor_id, &weapon_rec);
    if (attack_kind != 3)
        G10_CombatApplyAttackKind(G10_CombatMgrGetInstance(), attack_kind, sub);
    attack_vec = G10_DefaultAttackVec;
    is_special = 0;
    key_a = weapon_rec.key;
    if (G10_ItemHasCategoryFlag(&key_a, 10) && (mode == 3 || mode == 8))
        is_special = 1;
    G10_ActorCalcAttackVec(&attack_vec, actor_id, &weapon_rec, is_special);
    if (mode == 4) {
        if (G10_ActorIsValidForVfx(actor_id))
            G10_LocalAttackComboFlag = 0;
        G10_CombatClearTargetLock(actor_id);
        match_first = 0;
        key_b = weapon_rec.key;
        if (G10_ItemHasCategoryFlag(&key_b, 11) && (weapon_rec.words[0] & 15) == 2)
            match_first = 1;
        match_second = 0;
        key_c = weapon_rec.key;
        if (G10_ItemHasCategoryFlag(&key_c, 13) && (weapon_rec.words[0] & 15) == 1)
            match_second = 1;
        if (G10_ActorIsValidForVfx(actor_id) || G10_ActorIsPartyMember(actor_id) || match_first || match_second)
            G10_CombatSpawnSpecialEffect(G10_CombatMgrGetInstance(), actor_id, &weapon_rec, attack_arg, &attack_vec);
    }
    G10_CombatDispatchAttack(G10_CombatMgrGetInstance(), actor_id, mode, attack_arg, combo_arg, &weapon_rec, &attack_vec);
}
