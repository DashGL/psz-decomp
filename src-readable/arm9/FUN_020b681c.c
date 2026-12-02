// FUN_020b681c - readable. matched: src/arm9/FUN_020b681c.c
/* Look up the armor bonus record for item_key and return its mapped ATA bonus if kind matches. */
#include <psz_engine_v2.h>

s32 ArmorBonus_GetAtaValue(void *ctx, EquipItemKey *item_key)
{
    EquipItemKey key_copy = *item_key;
    ArmorBonusRecord *rec = ItemDB_LookupArmorBonus(&key_copy);

    if (rec && rec->bonus_kind == BONUS_KIND_ATA)
        return ItemDB_MapBonusValue(rec->bonus_kind, rec->mod_value);
    return 0;
}
