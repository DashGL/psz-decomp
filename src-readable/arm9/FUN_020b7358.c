// FUN_020b7358 - readable. matched: src/arm9/FUN_020b7358.c
/* Gather the actor's equipped items and sum bonuses for the mapped bonus_idx. */
#include <psz_engine_v2.h>

u32 CharStat_GetMappedUnitBonus(void *actor, u32 bonus_idx)
{
    u32 equip_buf[EQUIP_ITEM_WORDS_TOTAL];

    CharStat_GatherEquipList(actor, equip_buf);
    return CharStat_SumEquipBonusKind(actor, equip_buf, g_UnitBonusIdMap[bonus_idx]);
}
