// FUN_0204d784 - readable. matched: src/arm9/FUN_0204d784.c
/* Destroy old weapon FX slots, query equipped weapon match, refresh animations, and reapply equip FX. */
#include <psz_stage_v4.h>

s32 WeaponFxHolder_RefreshEquip(WeaponFxHolderV4 *holder, s32 slot_arg)
{
    u32 item_buf[4];
    s32 slot_idx;
    s32 matched;
    for (slot_idx = 0; slot_idx < PLAYER_WEAPON_HOLDER_SLOTS; slot_idx++) {
        if (holder->slots[slot_idx]) {
            AuraFxNode_VirtualDestroy(holder->slots[slot_idx]);
            holder->slots[slot_idx] = 0;
        }
    }
    BattleItemEntry_ClearV4(item_buf);
    if (holder->owner_actor)
        BattleItemEntry_CopyV4(item_buf, &holder->owner_actor->item_key);
    matched = WeaponEquip_MatchesSlotV4(item_buf, slot_arg);
    if (matched)
        WeaponFxHolder_UpdateV4(holder);
    if (holder->owner_actor)
        WeaponFxHolder_ApplyEquipV4(holder, item_buf);
    return matched;
}
