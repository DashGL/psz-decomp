// FUN_020b646c - readable. matched: src/arm9/FUN_020b646c.c
/* Look up the DFP equipment-set bonus (relation slot 2) for two item keys. */
#include <psz_engine_v2.h>

s32 EquipSet_GetDfpBonus(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key)
{
    EquipItemKey key_a;
    EquipItemKey key_b;
    EquipSetRelation rel;

    key_b = *right_key;
    key_a = *left_key;
    rel = *EquipSet_LookupRelation(&key_a, &key_b);
    return rel.bonuses[2];
}
