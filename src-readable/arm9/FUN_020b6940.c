// FUN_020b6940 - readable. matched: src/arm9/FUN_020b6940.c
/* Compute armor defense value from base database defense plus twice the grind count. */
#include <psz_engine_v2.h>

s32 ArmorStat_CalcDefValue(void *ctx, ArmorItemPacket *armor_pkt)
{
    s32 def_total = 0;

    if (armor_pkt->key.bytes[0] == ITEM_CATEGORY_ARMOR) {
        EquipItemKey key_copy = armor_pkt->key;
        ArmorDefInfo *info = ItemDB_LookupEquipInfo(&key_copy);
        if (info) {
            def_total += info->def_val;
            def_total += ENG2_ITEM_GRIND_BONUS(armor_pkt->grind_word);
        }
    }
    return def_total;
}
