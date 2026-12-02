// FUN_0204eff0 - readable. matched: src/arm9/FUN_0204eff0.c
/* Apply a revive item effect to a fallen party member when the item carries the revive use flag. */
#include <psz_combat.h>

s32 BattleItem_TryApplyRevive(s32 slot_idx, const BattleItemKey *item_key)
{
    s32 applied = 0;
    BattlePartyActor *actor = PartyMgr_GetMemberActor(slot_idx);
    BattleItemKey key_copy;
    GeneralItemParam *item_param;

    key_copy = *item_key;
    item_param = CombatItemDB_GetGeneralParam(&key_copy);
    if (item_param && actor &&
        GeneralItemParam_HasUseFlag(item_param, GENERAL_ITEM_FLAG_REVIVE) &&
        BattlePartyActor_IsDead(actor)) {
        BattleParty_ApplyReviveEffect(slot_idx, slot_idx, 1, BATTLE_REVIVE_EFFECT_ID);
        applied = 1;
    }
    return applied;
}
