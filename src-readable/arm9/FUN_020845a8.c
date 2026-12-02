// FUN_020845a8 - readable. matched: src/arm9/FUN_020845a8.c
/* Look up an armor/protector's 16-byte parameter record from item/proprm.rel. */
#include <psz_item.h>

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;

void *ItemParamDB_GetArmorRecord(const ItemDesc *desc)
{
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        ArmorParamTable *table = db->slots[1].table;
        if (table) {
            if (Item_HasCategory(desc, ITEM_CAT_ARMOR)) {
                int subcat = desc->category;
                int tier = desc->tier;

                if (subcat < 4 && tier < ITEM_RARITY_TIER_COUNT) {
                    int bucket = tier + 4 * subcat;
                    const volatile ArmorParamTable *vtable = table; /* note: keeps offset load order (measured) */
                    const volatile ItemDesc *vdesc = desc;          /* note: keeps sub_id load order (measured) */
                    int base = vtable->offsets[bucket];
                    int idx = base + vdesc->sub_id;

                    if (idx < table->offsets[bucket + 1])
                        return table->entries + 16 * idx;
                }
            }
            return 0;
        }
    }
    return 0;
}
