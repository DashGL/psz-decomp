// FUN_020b8704 - readable. matched: src/arm9/FUN_020b8704.c
/* Populate a full physical, ranged, or Photon Art attack parameter block from an actor's equipped gear and action id. */
#include "psz_arm9_final_d.h"

#pragma always_inline on

static inline bool is_tech_weapon(const FdEquipItem *weapon)
{
    if (FD_AS_INT(weapon->category) >= 14 && FD_AS_INT(weapon->category) <= 16)
        return true;
    return false;
}

static inline bool is_gun_weapon(const FdEquipItem *weapon)
{
    if (FD_AS_INT(weapon->category) >= 8 && FD_AS_INT(weapon->category) <= 13)
        return true;
    return false;
}

extern "C" void FdCombat_BuildWeaponAttack(FdBattleActor *actor, FdAttackParam *out, int action)
{
    FdEquipItem weapon;
    FdEquipItem armor;
    FdEquipItem accessory;

    actor->get_weapon(&weapon);
    actor->get_armor(&armor);
    actor->get_accessory(&accessory);

    int has_trait = FdItem_HasSpecialTrait(&weapon, 10);
    bool non_special = false;
    bool special = false;
    if (has_trait) {
        if (action == 16 || action == 17)
            special = true;
        non_special = !special;
    }

    out->is_support = 0;
    out->attack_mode = 0;

    int is_not_tech = !is_tech_weapon(&weapon);
    if (is_not_tech) {
        int stat_override = FdActor_GetSpecialStatOverride(actor);
        if (stat_override)
            out->base_atk = FdStat_CalcBaseAtp(actor->stat_sub, stat_override);
        else {
            int factor = FdStatus_GetStatMultiplier(&actor->status_mgr, 0);
            out->base_atk = (FdStat_CalcBaseAtp(actor->stat_sub, 0) * factor) >> 12;
        }
        out->bonus_atk = 0;
        out->bonus_atk += FdStat_CalcArmorAtp(actor->stat_sub, &armor);
        out->bonus_atk += FdStat_CalcBuffAtp(actor->stat_sub);
        out->bonus_atk += FdStat_CalcClassAtp(actor->stat_sub);
        out->bonus_atk += FdStat_CalcEquipSetAtp(actor->stat_sub, &weapon, &accessory);
        out->weapon_atk = 0;
        if (!FdItem_IsEmpty(&weapon)) {
            out->weapon_atk += FdStat_CalcWeaponAtp(actor->stat_sub, &weapon, 1);
            out->weapon_atk += FdStat_CalcGrindAtp(actor->stat_sub, &weapon);
            if (special)
                out->weapon_atk = FD_FX_MUL(out->weapon_atk, FD_FX_HALF);
        }
    } else {
        int stat_override = FdActor_GetSpecialStatOverride(actor);
        if (stat_override)
            out->base_atk = FdStat_CalcBaseMst(actor->stat_sub, stat_override);
        else {
            int factor = FdStatus_GetStatMultiplier(&actor->status_mgr, 0);
            out->base_atk = (FdStat_CalcBaseMst(actor->stat_sub, 0) * factor) >> 12;
        }
        out->bonus_atk = 0;
        out->bonus_atk += FdStat_CalcArmorMst(actor->stat_sub, &armor);
        out->bonus_atk += FdStat_CalcBuffMst(actor->stat_sub);
        out->bonus_atk += FdStat_CalcClassMst(actor->stat_sub);
        out->bonus_atk += FdStat_CalcEquipSetMst(actor->stat_sub, &weapon, &accessory);
        out->weapon_atk = 0;
        if (!FdItem_IsEmpty(&weapon)) {
            out->weapon_atk += FdStat_CalcWeaponBaseStat(FD_AS_PTR_AS(FdStatSubObj, actor->stat_sub), FD_AS_PTR_AS(FdItemKey, &weapon), 1);
            out->weapon_atk += FdStat_CalcGrindMst(actor->stat_sub, &weapon);
        }
    }

    if (is_gun_weapon(&weapon) && !non_special) {
        u8 info[24];
        FdItemKey key_copy;
        out->attack_mode = 1;
        key_copy = FD_AS_ITEM_KEY_REF(weapon);
        if (FdItemDB_GetWeaponLimits(actor->owner_id, &key_copy, info))
            out->range_val = info[8] << 9;
        if (special)
            out->range_val = FD_FX_MUL(out->range_val, 8192);
    }

    if (!FdItem_IsEmpty(&weapon)) {
        out->attr_bonus[0] = FdItem_GetAttrPercent(&weapon, 1);
        out->attr_bonus[1] = FdItem_GetAttrPercent(&weapon, 2);
        out->attr_bonus[2] = FdItem_GetAttrPercent(&weapon, 3);
        out->attr_bonus[3] = FdItem_GetAttrPercent(&weapon, 4);
        out->weapon_mastery = FdActor_GetWeaponMastery(actor, weapon.category);
    }

    if (action > 7 && action <= 15)
        out->hit_level = FdStat_GetActionHitLevel(actor->stat_sub, action, FdActor_GetPaArg(actor), actor->combo_extra);
    else
        out->hit_level = FdStat_GetActionHitLevel(actor->stat_sub, action, FdActor_GetActionArg(actor, actor->action_slot), actor->combo_extra);

    if (action == 4 || action == 5 || action == 6 || action == 17)
        out->power_scale = 0x1666;
    else
        out->power_scale = FD_FX_ONE;

    out->action_scale = FD_FX_ONE;
    if (action >= 7 && action <= 15 && !FdItem_IsEmpty(&weapon))
        out->action_scale = (FD_AS_U32(FdItemDB_GetPaMultiplier(weapon.category, weapon.flags_word & 0xf)[0]) << 12) / 100U;

    if (actor->charge_scale > FD_FX_ONE)
        out->action_scale = FD_FX_MUL(out->action_scale, actor->charge_scale);
    out->action_scale = FD_FX_MUL(out->action_scale, 0x51f);

    out->base_ata = FdStat_CalcBaseAta(actor->stat_sub);
    out->bonus_ata = 0;
    out->bonus_ata += FdStat_CalcArmorAta(actor->stat_sub, &armor);
    out->bonus_ata += FdStat_CalcBuffAta(actor->stat_sub);
    out->bonus_ata += FdStat_CalcClassAta(actor->stat_sub);
    out->bonus_ata += FdStat_CalcEquipSetAta(actor->stat_sub, &weapon, &accessory);

    if (!FdItem_IsEmpty(&weapon))
        out->weapon_ata = FdStat_CalcWeaponAta(actor->stat_sub, &weapon, 0);
    else
        out->weapon_ata = 0;

    switch (action) {
    case 1:
        out->ata_scale = FD_FX_ONE;
        break;
    case 2:
        out->ata_scale = 0x1266;
        break;
    case 3:
        out->ata_scale = 0x14cc;
        break;
    case 4:
    case 17:
        out->ata_scale = 3072;
        break;
    case 5:
        out->ata_scale = 0xe14;
        break;
    case 6:
        out->ata_scale = 0xfae;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        out->ata_scale = (FD_AS_U32(FdItemDB_GetPaMultiplier(weapon.category, weapon.flags_word & 0xf)[1]) << 12) / 100U;
        break;
    default:
        out->ata_scale = FD_FX_ONE;
        break;
    }

    out->crit_rate = actor->get_crit_rate();
    out->crit_bonus = FdStat_GetCritBonus(actor->stat_sub);
    out->crit_mult = FdStat_GetCritMult(actor->stat_sub);

    if (!FdItem_IsEmpty(&weapon)) {
        u8 info[24];
        FdItemKey key_copy;
        key_copy = FD_AS_ITEM_KEY_REF(weapon);
        if (FdItemDB_GetWeaponLimits(actor->owner_id, &key_copy, info)) {
            int bits = FD_AS_INT(weapon.elem_word);
            int element = (bits & 0x3e000) >> 13;
            int level = ((bits & 0xe00) >> 9) + FdStat_GetElemLevelBonus(actor->stat_sub);
            if (level > 5)
                level = 5;
            if (element) {
                out->elem_id = element;
                out->elem_level = level;
                out->elem_rate = FD_AS_S8(info[11]);
                if (element == 13)
                    FdCombat_ClearElemProc(&out->elem_id);
                else if (element == 9 && actor->current_hp > FD_FX_MUL(actor->max_hp, 0x555))
                    FdCombat_ClearElemProc(&out->elem_id);
            }
        }
    }

    out->current_hp = actor->current_hp;
    if (actor->low_hp_flag)
        out->flags |= 1;
    if (actor->charge_scale > FD_FX_ONE)
        out->charge_tier = 2;
    {
        FdItemKey key_copy = FD_AS_ITEM_KEY_REF(weapon);
        FdWeaponMeta *meta = FdItemDB_GetWeaponMeta(&key_copy);
        if (meta && FD_AS_INT(meta->special_flag) > 0)
            out->flags |= 16;
    }
    if (FdItem_HasSpecialTrait(&weapon, 16))
        out->flags |= 32;
    if (FdItem_HasSpecialTrait(&weapon, 12))
        out->flags |= 64;
}
