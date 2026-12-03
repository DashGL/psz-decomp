// FUN_020b940c - readable. matched: src/arm9/FUN_020b940c.c
/* Populate a full actor defense parameter block (DFP, EVP, elemental resists, max HP/PP, and active status masks). */
#include "psz_arm9_final_d.h"

extern "C" void FdCombat_BuildDefenseFull(FdBattleActor *actor, FdDefenseParam *out)
{
    FdEquipItem weapon, armor, accessory;
    int stat_override, factor, stat_val, elem_idx;

    actor->get_weapon(&weapon);
    actor->get_armor(&armor);
    actor->get_accessory(&accessory);
    stat_override = FdActor_GetSpecialStatOverride(actor);
    if (stat_override)
        stat_val = FdStat_CalcBaseDfp(actor->stat_sub, stat_override);
    else {
        factor = FdStatus_GetStatMultiplier(&actor->status_mgr, 1);
        stat_val = (FdStat_CalcBaseDfp(actor->stat_sub, 0) * factor) >> 12;
    }
    out->base_def = stat_val;
    out->bonus_def = 0;
    out->bonus_def += FdStat_CalcArmorDfp(actor->stat_sub, &armor);
    out->bonus_def += FdStat_CalcWeaponDfp(actor->stat_sub, &weapon);
    out->bonus_def += FdStat_CalcClassDfp(actor->stat_sub);
    out->bonus_def += FdStat_CalcEquipSetDfp(actor->stat_sub, &weapon, &accessory);
    if (!FdItem_IsEmpty(&accessory)) {
        out->unit_def = FdStat_CalcUnitDfp(actor->stat_sub, &accessory);
        for (elem_idx = 0; elem_idx < 5; ++elem_idx)
            out->elem_resist[elem_idx] = FdStat_CalcUnitResist(actor->stat_sub, &accessory, elem_idx);
    } else {
        out->unit_def = 0;
        for (elem_idx = 0; elem_idx < 5; ++elem_idx)
            out->elem_resist[elem_idx] = 0;
    }
    stat_val = FdStat_CalcBaseEvp(actor->stat_sub);
    out->base_mst = (stat_val * FdStatus_GetStatMultiplier(&actor->status_mgr, 1)) >> 12;
    out->bonus_mst = 0;
    out->bonus_mst += FdStat_CalcArmorEvp(actor->stat_sub, &armor);
    out->bonus_mst += FdStat_CalcWeaponEvp(actor->stat_sub, &weapon);
    out->bonus_mst += FdStat_CalcClassEvp(actor->stat_sub);
    out->bonus_mst += FdStat_CalcEquipSetEvp(actor->stat_sub, &weapon, &accessory);
    if (!FdItem_IsEmpty(&accessory))
        out->unit_mst = FdStat_CalcUnitEvp(actor->stat_sub, &accessory);
    else
        out->unit_mst = 0;
    out->evade_base = FdStat_GetEvadeBase(actor->stat_sub);
    out->evade_bonus = FdStat_GetEvadeBonus(actor->stat_sub);
    out->evade_extra = FdStat_GetEvadeExtra(actor->stat_sub);
    out->max_hp = actor->max_hp;
    out->max_pp = actor->max_pp;
    {
        int *status_ptr = &actor->status_mgr;
        out->status_a = FdStatus_GetMask(status_ptr);
        out->status_b = FdStatus_GetMask(status_ptr);
    }
}
