// FUN_020aa594 - readable. matched: src/arm9/FUN_020aa594.c
//
// Populates a player's technique attack stat block from equipped weapon,
// armor, and mag: sets support/status flags, MST totals, weapon technique
// bonus, power/cast multipliers, and technique status effect parameters.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerCombat_BuildTechAttack(FcAttackSourceActor *actor, FcAttackStatOut *out, int tech_id)
{
    int weapon[4], armor[4], mag[4];
    int special, factor, sum, multiplier;
    int param_a, param_b, param_c;

    actor->equip.get_weapon(weapon);
    actor->equip.get_armor(armor);
    actor->equip.get_mag(mag);

    if (tech_id == 29)
        out->attack_mode = 1;
    else if (tech_id == 32) {
        out->attack_mode = 1;
        out->special_flags |= 1;
        out->special_val = 10;
    } else if (tech_id == 30) {
        out->attack_mode = 1;
        out->special_flags |= 1;
        out->special_bits |= 1;
    } else if (tech_id == 31) {
        out->attack_mode = 1;
        out->special_flags |= 1;
        out->special_bits |= 2;
    } else
        out->attack_mode = 0;

    out->range_type = 2;
    out->tech_power = FC_EquipGetTechRank(&actor->equip, tech_id);
    special = FC_ActorGetSpecialBase(actor);
    if (special)
        out->base_stat = FC_EquipGetBaseMst(&actor->equip, special);
    else {
        factor = FC_StatusGetBuffFactor(actor->status_ctx, 0);
        out->base_stat = (FC_EquipGetBaseMst(&actor->equip, 0) * factor) >> 12;
    }
    out->equip_stat = 0;
    out->equip_stat += FC_EquipGetArmorMst(&actor->equip, armor);
    out->equip_stat += FC_EquipGetMagMst(&actor->equip);
    out->equip_stat += FC_EquipGetUnitMst(&actor->equip);
    out->equip_stat += FC_EquipGetSetMst(&actor->equip, weapon, mag);
    out->weapon_stat = 0;
    if (!FC_ItemIsEmpty(weapon)) {
        sum = 0;
        sum += FC_EquipGetWeaponMst(&actor->equip, weapon, 1);
        sum += FC_EquipGetWeaponGrindMst(&actor->equip, weapon);
        multiplier = FC_EquipGetWeaponTechMult(&actor->equip, weapon, tech_id);
        out->weapon_stat = FC_FX_MUL_ROUND(sum, multiplier);
    }
    out->pa_mult = FC_EquipGetTechPowerMult(&actor->equip, tech_id);
    out->attack_mult = FC_EquipGetTechCastMult(&actor->equip, tech_id);
    multiplier = actor->charge_mult;
    if (multiplier > 4096)
        out->pa_mult = FC_FX_MUL_ROUND(out->pa_mult, multiplier);
    out->actor_query = actor->query_actor_bonus();
    out->buff_a = FC_EquipGetBuffA(&actor->equip);
    out->buff_b = FC_EquipGetBuffB(&actor->equip);
    out->cur_hp = actor->cur_hp;
    if (actor->crit_flag)
        out->bonus_flags |= 1;
    if (actor->charge_mult > 4096)
        out->charge_tier = 2;
    out->target_kind = FC_EquipGetTechTarget(&actor->equip, tech_id);
    param_a = -1;
    param_b = 1;
    param_c = 0;
    if (FC_EquipGetTechExtraParams(&param_a, &param_b, &param_c, tech_id)) {
        out->tech_param_a = param_a;
        out->tech_param_b = param_b;
        out->tech_param_c = param_c;
        out->tech_param_d = 0;
    }
}

#ifdef __cplusplus
}
#endif
