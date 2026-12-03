// FUN_020b8df8 - readable. matched: src/arm9/FUN_020b8df8.c
/* Populate a technique attack or support parameter block from an actor's MST stats, weapon tech bonus, and technique kind. */
#include "psz_arm9_final_d.h"

extern "C" void FdCombat_BuildTechAttack(FdBattleActor *actor, FdAttackParam *out, int tech_kind)
{
    FdEquipItem weapon, armor, accessory;
    int stat_override, factor, weapon_sum, scale;

    actor->get_weapon(&weapon);
    actor->get_armor(&armor);
    actor->get_accessory(&accessory);
    if (tech_kind == 29)
        out->is_support = 1;
    else if (tech_kind == 32) {
        out->is_support = 1;
        out->support_flags |= 1;
        out->heal_rate = 10;
    } else if (tech_kind == 30) {
        out->is_support = 1;
        out->support_flags |= 1;
        out->buff_mask |= 1;
    } else if (tech_kind == 31) {
        out->is_support = 1;
        out->support_flags |= 1;
        out->buff_mask |= 2;
    } else
        out->is_support = 0;
    out->attack_mode = 2;
    out->tech_param = FdStat_GetTechParam(actor->stat_sub, tech_kind);
    stat_override = FdActor_GetSpecialStatOverride(actor);
    if (stat_override)
        out->base_atk = FdStat_CalcBaseMst(actor->stat_sub, stat_override);
    else {
        factor = FdStatus_GetStatMultiplier(&actor->status_mgr, 0);
        out->base_atk = (FdStat_CalcBaseMst(actor->stat_sub, 0) * factor) >> 12;
    }
    out->bonus_atk = 0;
    out->bonus_atk += FdStat_CalcArmorMst(actor->stat_sub, &armor);
    out->bonus_atk += FdStat_CalcBuffMst(actor->stat_sub);
    out->bonus_atk += FdStat_CalcClassMst(actor->stat_sub);
    out->bonus_atk += FdStat_CalcEquipSetMst(actor->stat_sub, &weapon, &accessory);
    out->weapon_atk = 0;
    if (!FdItem_IsEmpty(&weapon)) {
        weapon_sum = 0;
        weapon_sum += FdStat_CalcWeaponBaseStat(FD_AS_PTR_AS(FdStatSubObj, actor->stat_sub), FD_AS_PTR_AS(FdItemKey, &weapon), 1);
        weapon_sum += FdStat_CalcGrindMst(actor->stat_sub, &weapon);
        scale = FdStat_CalcTechBonus(actor->stat_sub, &weapon, tech_kind);
        out->weapon_atk = FD_FX_MUL(weapon_sum, scale);
    }
    out->action_scale = FdStat_GetTechActionScale(actor->stat_sub, tech_kind);
    out->power_scale = FdStat_GetTechPowerScale(actor->stat_sub, tech_kind);
    scale = actor->charge_scale;
    if (scale > FD_FX_ONE)
        out->action_scale = FD_FX_MUL(out->action_scale, scale);
    if (!out->is_support)
        out->action_scale = FD_FX_MUL(out->action_scale, 1024);
    else
        out->action_scale = FD_FX_MUL(out->action_scale, 3072);
    out->crit_rate = actor->get_crit_rate();
    out->crit_bonus = FdStat_GetCritBonus(actor->stat_sub);
    out->crit_mult = FdStat_GetCritMult(actor->stat_sub);
    out->current_hp = actor->current_hp;
    if (actor->low_hp_flag)
        out->flags |= 1;
    if (actor->charge_scale > FD_FX_ONE)
        out->charge_tier = 2;
    out->hit_level = FdStat_GetTechHitLevel(actor->stat_sub, tech_kind);
    {
        int status_type = -1, status_level = 1, status_rate = 0;
        if (FdStat_GetTechStatusInfo(&status_type, &status_level, &status_rate, tech_kind)) {
            out->status_type = status_type;
            out->status_level = status_level;
            out->status_rate = status_rate;
            out->status_flag = 0;
        }
    }
}
