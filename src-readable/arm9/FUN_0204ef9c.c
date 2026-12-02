// FUN_0204ef9c - readable. matched: src/arm9/FUN_0204ef9c.c
/* Apply a healing item effect to a living party member when the item carries the heal use flag. */
#include <psz_combat.h>

s32 BattleItem_TryApplyHeal(s32 slot_idx, const BattleItemKey *item_key)
{
    s32 applied = 0;
    BattlePartyActor *actor = PartyMgr_GetMemberActor(slot_idx);
    BattleItemKey key_copy;
    GeneralItemParam *item_param;

    key_copy = *item_key;
    item_param = CombatItemDB_GetGeneralParam(&key_copy);
    if (item_param && actor &&
        GeneralItemParam_HasUseFlag(item_param, GENERAL_ITEM_FLAG_HEAL) &&
        !BattlePartyActor_IsDead(actor)) {
        BattleParty_ApplyHealEffect(slot_idx, slot_idx, 1);
        applied = 1;
    }
    return applied;
}
