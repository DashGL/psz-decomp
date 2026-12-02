// FUN_0208b7d0 - readable. matched: src/arm9/FUN_0208b7d0.c
/* Check whether a consumable item is allowed to be used in the player's current field or lobby context. */
#include <psz_ui_v6.h>

s32 ItemSlot_IsUsableInContext(ItemDescPanel *panel, ItemSlotEntry *item)
{
    if (UiV6_IsPlayerSessionActive(UiV6_GetPlayerSession()) == 1) {
        FieldPlayerSettings *settings = UiV6_GetPlayerSettings(UiV6_GetPlayerSession());
        if (UiV6_ItemMatchesCategory(item, ITEM_KIND_CONSUMABLE)) {
            ItemCodeKey key_c;
            ItemCodeKey key_b;
            ItemCodeKey key_a;

            if (settings->area_mode != FIELD_MODE_LOBBY) {
                key_c = item->key;
                if (UiV6_ItemMatchesSubKind(&key_c, ITEM_SUBKIND_UNIT_MAT_2))
                    return 0;
            }
            if (settings->area_mode == FIELD_MODE_LOBBY) {
                key_b = item->key;
                if (UiV6_ItemMatchesSubKind(&key_b, ITEM_SUBKIND_UNIT_MAT_0) &&
                    UiV6_ItemMatchesCode(item, ITEM_SUBKIND_RESTRICTED_CODE))
                    return 0;
            }
            key_a = item->key;
            if (UiV6_ItemMatchesSubKind(&key_a, ITEM_SUBKIND_UNIT_MAT_1)) {
                if (settings->area_mode == FIELD_MODE_LOBBY)
                    return 0;
                if (panel->context_owner && !UiV6_ContextAllowsItem(panel->context_owner, item))
                    return 0;
            }
        }
    }
    return 1;
}
