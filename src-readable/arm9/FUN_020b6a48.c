// FUN_020b6a48 - readable. matched: src/arm9/FUN_020b6a48.c
/* Look up the EVP equipment-set bonus (relation slot 3) for two item keys. */
#include <psz_engine_v2.h>

s32 EquipSet_GetEvpBonus(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key)
{
    EquipItemKey key_a;
    EquipItemKey key_b;
    EquipSetRelation rel;

    key_b = *right_key;
    key_a = *left_key;
    rel = *EquipSet_LookupRelation(&key_a, &key_b);
    return rel.bonuses[3];
}
