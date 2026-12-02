// FUN_020b7030 - readable. matched: src/arm9/FUN_020b7030.c
/* Return the effective technique level for tech_idx, adding unit boosts up to the class cap. */
#include <psz_engine_v2.h>

s32 CharStat_GetTechLevel(CharStatBlock *stats, s32 tech_idx)
{
    s32 equip_buf[EQUIP_ITEM_WORDS_TOTAL];
    s32 cur_level = 0;

    if (tech_idx >= 0 && tech_idx < TECH_SLOT_COUNT) {
        cur_level = stats->tech_levels[tech_idx];
        if (cur_level > 0) {
            s32 max_level;
            CharStat_GatherEquipList(stats, equip_buf);
            cur_level += CharStat_SumEquipBonusKind(stats, equip_buf, BONUS_KIND_TECH_BOOST);
            max_level = TechDB_GetMaxLevel(tech_idx, stats->race, stats->class_type);
            if (cur_level > max_level)
                cur_level = max_level;
        }
    }
    return cur_level;
}
