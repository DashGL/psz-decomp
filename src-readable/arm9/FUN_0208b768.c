// FUN_0208b768 - readable. matched: src/arm9/FUN_0208b768.c
/* Return an item-equip error code (45 locked slot, 46 unusable, or -1 if valid/ignored). */
#include <psz_net_ext.h>

s32 ItemEquip_GetErrorCode(void *equip_ctx, void *item_entry, s32 slot_idx)
{
    if (slot_idx == ITEM_EQUIP_ERR_NONE || PlayerEquipItem_IsEmpty(item_entry))
        return ITEM_EQUIP_ERR_NONE;
    if (!SaveMgr_IsFieldActive(SaveMgr_GetInstance()))
        return ITEM_EQUIP_ERR_NONE;
    if (ItemEquip_GetSlotLockState(equip_ctx, slot_idx) == 1)
        return ITEM_EQUIP_ERR_SLOT_LOCKED;
    if (!ItemEquip_MatchesClass(equip_ctx, item_entry))
        return ITEM_EQUIP_ERR_UNUSABLE;
    if (ItemEquip_IsAllowedForActor(equip_ctx, item_entry) == 0)
        return ITEM_EQUIP_ERR_UNUSABLE;
    return ITEM_EQUIP_ERR_NONE;
}
