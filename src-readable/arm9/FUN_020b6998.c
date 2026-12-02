// FUN_020b6998 - readable. matched: src/arm9/FUN_020b6998.c
/* Look up the armor bonus record for a non-empty item_key and return its mapped EVP bonus. */
#include <psz_engine_v2.h>

s32 ArmorBonus_GetEvpValue(void *ctx, EquipItemKey *item_key)
{
    if (!EquipItem_IsEmpty(item_key)) {
        EquipItemKey key_copy = *item_key;
        ArmorBonusRecord *rec = ItemDB_LookupArmorBonus(&key_copy);
        if (rec) {
            s32 kind_id = rec->bonus_kind;
            if (kind_id == BONUS_KIND_EVP)
                return ItemDB_MapBonusValue(kind_id, rec->mod_value);
        }
    }
    return 0;
}
