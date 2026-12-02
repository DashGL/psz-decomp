// FUN_02070110 - readable. matched: src/arm9/FUN_02070110.c
/* Validate an item key's category and sub-type, apply it to the actor's equip handle, and refresh. */
#include <psz_gameplay_v4.h>

void FieldActorEquip_ApplySlotItem(ActorEquipOwner *owner, const ActorEquipKey *item_key, s32 equip_arg)
{
    ActorEquipKey cat_key = *item_key;

    if (Gp4_EquipValidateCategory(&cat_key, EQUIP_ITEM_CATEGORY_CHECK)) {
        ActorEquipKey sub_key = *item_key;
        if (Gp4_EquipValidateSub(&sub_key, EQUIP_ITEM_SUB_CHECK)
            && Gp4_EquipApplyHandle(owner->equip_handle, item_key->bytes[2], equip_arg))
            Gp4_ActorRefreshEquip(owner);
    }
}
