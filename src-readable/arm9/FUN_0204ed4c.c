// FUN_0204ed4c - readable. matched: src/arm9/FUN_0204ed4c.c
/* Apply a usable battle item to either the local player or all active party members if party-wide. */
#include <psz_stage_v5.h>

void BattleItem_ApplyPartyItemV5(u32 actor_id, WeaponKey4V5 *item_key)
{
    PlayerActorV5 *actor = PartyMgr_GetActorByIdV5(actor_id);
    WeaponKey4V5 key_copy = *item_key;
    void *item_def = ItemDB_FindItemV5(&key_copy);

    if (item_def && actor) {
        s32 affects_all = ItemDB_HasFlagV5(item_def, FX_V5_ITEM_PARTY_FLAG);
        s32 slot_idx;
        for (slot_idx = 0; slot_idx <= FX_V5_PARTY_SLOT_LAST; slot_idx++) {
            if (STAGE_V5_IS_EQ_BOOL(ActorId_GetPartyKindV5(slot_idx), 1) || affects_all) {
                if (PartyMgr_IsLocalSlotV5(slot_idx)) {
                    BattleItem_PreApplyA_V5(slot_idx, item_key);
                    BattleItem_PreApplyB_V5(slot_idx, item_key);
                    BattleItem_ApplyEffectV5(slot_idx, item_key);
                }
            }
        }
    }
}
