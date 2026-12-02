// FUN_020b6a90 - readable. matched: src/arm9/FUN_020b6a90.c
/* Compute armor evasion value from base database EVP plus twice the grind count. */
#include <psz_engine_v2.h>

s32 ArmorStat_CalcEvpValue(void *ctx, ArmorItemPacket *armor_pkt)
{
    s32 evp_total = 0;

    if (armor_pkt->key.bytes[0] == ITEM_CATEGORY_ARMOR) {
        EquipItemKey key_copy = armor_pkt->key;
        ArmorEvpInfo *info = ItemDB_LookupEquipInfo(&key_copy);
        if (info) {
            evp_total += info->evp_val;
            evp_total += ENG2_ITEM_GRIND_BONUS(armor_pkt->grind_word);
        }
    }
    return evp_total;
}
