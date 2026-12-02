// FUN_020b5ce4 - readable. matched: src/arm9/FUN_020b5ce4.c
/* Compute total character DFP from base, mag, armor, unit, and equipment-set bonuses. */
#include <psz_engine_v2.h>

s32 CharStat_CalcTotalDfp(CharStatBlock *stats, void *armor, MagItemDesc *mag, void *weapon, void *unit_list)
{
    s32 base_dfp = stats->base_dfp + stats->mat_dfp;
    s32 unit_bonus = CharStat_SumEquipBonusKind(stats, unit_list, BONUS_KIND_DFP);
    s32 equip_dfp = CharStat_GetEquipBaseDfp(stats, armor, 1);
    s32 set_bonus = EquipSet_GetDfpBonus(stats, armor, weapon);
    s32 armor_bonus = CharStat_GetArmorBonusDfp(stats);
    s32 mag_bonus = MagStat_GetGuardBonus(stats, mag);

    return equip_dfp + (set_bonus + (unit_bonus + (armor_bonus + (base_dfp + mag_bonus))));
}
