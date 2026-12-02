// FUN_020b6850 - readable. matched: src/arm9/FUN_020b6850.c
/* Gather the actor's equipped items and sum all ATA unit bonuses. */
#include <psz_engine_v2.h>

u32 UnitBonus_CalcTotalAta(void *actor)
{
    EquipItemSlot equip_buf[EQUIP_ITEM_LIST_COUNT];

    CharStat_GatherEquipList(actor, equip_buf);
    return UnitBonus_SumAtaFromList(actor, equip_buf);
}
