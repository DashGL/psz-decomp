// FUN_020b69dc - readable. matched: src/arm9/FUN_020b69dc.c
/* Gather the actor's equipped items and sum all EVP unit bonuses. */
#include <psz_engine_v2.h>

u32 UnitBonus_CalcTotalEvp(void *actor)
{
    EquipItemSlot equip_buf[EQUIP_ITEM_LIST_COUNT];

    CharStat_GatherEquipList(actor, equip_buf);
    return UnitBonus_SumEvpFromList(actor, equip_buf);
}
