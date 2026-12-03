// FUN_020a9da0 - readable. matched: src/arm9/FUN_020a9da0.c
//
// Populates a player's weapon or Photon Art attack stat block from equipped
// weapon/armor/mag, computing ATP/MST, gun range, attribute percents, PA
// power and accuracy multipliers, elemental proc eligibility, and attack flags.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerCombat_BuildWeaponAttack(FcAttackSourceActor *actor, FcAttackStatOut *out, int action)
{
    FcMeleeItemBuf weapon;
    u32 armor[4], mag[4];

    actor->equip.get_weapon(weapon.words);
    actor->equip.get_armor(armor);
    actor->equip.get_mag(mag);

    int has_prop10 = FC_WeaponHasSpecialProp(weapon.words, 10);
    int non_special = 0;
    int special = 0;
    if (has_prop10) {
        if (action == 16 || action == 17)
            special = 1;
        non_special = !special;
    }

    out->attack_mode = 0;
    out->range_type = 0;

    int is_rod;
    if (FC_AS_INT(weapon.bytes[1]) >= 14 && FC_AS_INT(weapon.bytes[1]) <= 16)
        is_rod = 1;
    else
        is_rod = 0;
    int not_rod = !is_rod;
    if (not_rod) {
        int base = FC_ActorGetSpecialBase(actor);
        if (base)
            out->base_stat = FC_EquipGetBaseAtp(&actor->equip, base);
        else {
            int factor = FC_StatusGetBuffFactor(actor->status_ctx, 0);
            out->base_stat = (FC_EquipGetBaseAtp(&actor->equip, 0) * factor) >> 12;
        }
        out->equip_stat = 0;
        out->equip_stat += FC_EquipGetArmorAtp(&actor->equip, armor);
        out->equip_stat += FC_EquipGetUnitAtp(&actor->equip);
        out->equip_stat += FC_EquipGetMagAtp(&actor->equip);
        out->equip_stat += FC_EquipGetSetAtp(&actor->equip, weapon.words, mag);
        out->weapon_stat = 0;
        if (!FC_ItemIsEmpty(weapon.words)) {
            out->weapon_stat += FC_EquipGetWeaponAtp(&actor->equip, weapon.words, 1);
            out->weapon_stat += FC_EquipGetWeaponGrindAtp(&actor->equip, weapon.words);
            if (special)
                out->weapon_stat = FC_FX_MUL_ROUND(out->weapon_stat, 2048);
        }
    } else {
        int base = FC_ActorGetSpecialBase(actor);
        if (base)
            out->base_stat = FC_EquipGetBaseMst(&actor->equip, base);
        else {
            int factor = FC_StatusGetBuffFactor(actor->status_ctx, 0);
            out->base_stat = (FC_EquipGetBaseMst(&actor->equip, 0) * factor) >> 12;
        }
        out->equip_stat = 0;
        out->equip_stat += FC_EquipGetArmorMst(&actor->equip, armor);
        out->equip_stat += FC_EquipGetMagMst(&actor->equip);
        out->equip_stat += FC_EquipGetUnitMst(&actor->equip);
        out->equip_stat += FC_EquipGetSetMst(&actor->equip, weapon.words, mag);
        out->weapon_stat = 0;
        if (!FC_ItemIsEmpty(weapon.words)) {
            out->weapon_stat += FC_EquipGetWeaponMst(&actor->equip, weapon.words, 1);
            out->weapon_stat += FC_EquipGetWeaponGrindMst(&actor->equip, weapon.words);
        }
    }

    int is_gun;
    if (FC_AS_INT(weapon.bytes[1]) >= 8 && FC_AS_INT(weapon.bytes[1]) <= 13)
        is_gun = 1;
    else
        is_gun = 0;
    if (is_gun && !non_special) {
        out->range_type = 1;
        u8 info[24];
        FcItemKey copy = weapon.key;
        if (FC_WeaponGetMultiHitInfo(actor->participant_id, &copy, info))
            out->gun_range = info[8] << 9;
        if (special)
            out->gun_range = FC_FX_MUL_ROUND(out->gun_range, 8192);
    }

    if (!FC_ItemIsEmpty(weapon.words)) {
        out->elem_pct[0] = FC_WeaponGetElemPct(weapon.words, 1);
        out->elem_pct[1] = FC_WeaponGetElemPct(weapon.words, 2);
        out->elem_pct[2] = FC_WeaponGetElemPct(weapon.words, 3);
        out->elem_pct[3] = FC_WeaponGetElemPct(weapon.words, 4);
        int wpn_type = weapon.bytes[1];
        int pa_id = weapon.words[1] & 15;
        if (action != 16 && action != 17 &&
            !(wpn_type == 10 && action >= 7 && action <= 15 && pa_id == 1) &&
            !(wpn_type == 12 && action >= 1 && action <= 3) &&
            !(wpn_type == 12 && action >= 7 && action <= 15 && (pa_id == 1 || pa_id == 3)) &&
            !(wpn_type == 12 && action == 11 && pa_id == 2))
            out->hit_stop = FC_ActorGetHitStopFrames(actor, wpn_type);
    }

    if (action > 7 && action <= 15)
        out->target_kind = FC_EquipCalcActionTarget(&actor->equip, action, FC_ActorGetPaTargetParam(actor), actor->combo_index);
    else
        out->target_kind = FC_EquipCalcActionTarget(&actor->equip, action, FC_ActorGetHitTargetParam(actor, actor->target_slot_id), actor->combo_index);

    if (action == 4 || action == 5 || action == 6 || action == 17)
        out->attack_mult = 0x1666;
    else
        out->attack_mult = 4096;
    out->pa_mult = 4096;
    if (action >= 7 && action <= 15 && !FC_ItemIsEmpty(weapon.words))
        out->pa_mult = (FC_AS_U32(FC_PhotonArtStatsFind(weapon.bytes[1], weapon.words[1] & 15)[0]) << 12) / 100U;
    if (actor->charge_mult > 4096)
        out->pa_mult = FC_FX_MUL_ROUND(out->pa_mult, actor->charge_mult);

    out->base_ata = FC_EquipGetBaseAta(&actor->equip);
    out->equip_ata = 0;
    out->equip_ata += FC_EquipGetArmorAta(&actor->equip, armor);
    out->equip_ata += FC_EquipGetUnitAta(&actor->equip);
    out->equip_ata += FC_EquipGetMagAta(&actor->equip);
    out->equip_ata += FC_EquipGetSetAta(&actor->equip, weapon.words, mag);
    if (!FC_ItemIsEmpty(weapon.words))
        out->weapon_ata = FC_EquipGetWeaponAta(&actor->equip, weapon.words, 0);
    else
        out->weapon_ata = 0;

    switch (action) {
    case 1: out->acc_mult = 4096; break;
    case 2: out->acc_mult = 0x1266; break;
    case 3: out->acc_mult = 0x14cc; break;
    case 4: case 17: out->acc_mult = 3072; break;
    case 5: out->acc_mult = 0xe14; break;
    case 6: out->acc_mult = 0xfae; break;
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        out->acc_mult = (FC_AS_U32(FC_PhotonArtStatsFind(weapon.bytes[1], weapon.words[1] & 15)[1]) << 12) / 100U;
        break;
    default: out->acc_mult = 4096; break;
    }

    out->actor_query = actor->query_actor_bonus();
    out->buff_a = FC_EquipGetBuffA(&actor->equip);
    out->buff_b = FC_EquipGetBuffB(&actor->equip);

    if (!FC_ItemIsEmpty(weapon.words)) {
        s8 info[24];
        FcItemKey copy = weapon.key;
        if (FC_WeaponGetMultiHitInfo(actor->participant_id, &copy, info)) {
            int bits = FC_AS_INT(weapon.words[2]);
            int elem = (bits & 0x3e000) >> 13;
            int boost = FC_EquipGetElemBoost(&actor->equip);
            int level = ((bits & 0xe00) >> 9) + boost;
            if (level > 5)
                level = 5;
            if (elem) {
                out->elem_id = elem;
                out->elem_level = level;
                out->elem_rate = info[11];
                if (elem == 13) {
                    int meseta = FC_SaveGetPlayer(FC_SaveGetInstance())->meseta;
                    if (meseta < FC_CelebElementMesetaCost(level))
                        FC_AttackClearElem(&out->elem_id);
                } else if (elem == 9 && actor->cur_hp > FC_FX_MUL_ROUND(actor->max_hp, 0x555))
                    FC_AttackClearElem(&out->elem_id);
            }
        }
    }

    out->cur_hp = actor->cur_hp;
    if (actor->crit_flag)
        out->bonus_flags |= 1;
    if (actor->charge_mult > 4096)
        out->charge_tier = 2;
    FcItemKey copy3 = weapon.key;
    FcWeaponDef *meta = FC_WeaponDefFind(&copy3);
    if (meta && FC_AS_INT(meta->is_special_bit) > 0)
        out->bonus_flags |= 16;
    if (FC_WeaponHasSpecialProp(weapon.words, 16))
        out->bonus_flags |= 32;
    if (FC_WeaponHasSpecialProp(weapon.words, 12))
        out->bonus_flags |= 64;
}

#ifdef __cplusplus
}
#endif
