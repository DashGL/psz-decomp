// FUN_020b65c8 - readable. matched: src/arm9/FUN_020b65c8.c
/* Look up the MST equipment-set bonus (relation slot 4) for two item keys. */
#include <psz_engine_v2.h>

s32 EquipSet_GetMstBonus(void *ctx, EquipItemKey *left_key, EquipItemKey *right_key)
{
    EquipItemKey key_a;
    EquipItemKey key_b;
    EquipSetRelation rel;

    key_b = *right_key;
    key_a = *left_key;
    rel = *EquipSet_LookupRelation(&key_a, &key_b);
    return rel.bonuses[4];
}
