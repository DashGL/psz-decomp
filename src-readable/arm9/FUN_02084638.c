// FUN_02084638 - readable. matched: src/arm9/FUN_02084638.c
/* Look up a general/consumable item's 4-byte record from item/genprm.rel. */
#include <psz_item.h>

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;

GeneralItemRecord *ItemParamDB_GetGeneralRecord(const ItemDesc *desc)
{
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        GeneralParamTable *table = db->slots[0].table;
        if (table) {
            if (Item_HasCategory(desc, ITEM_CAT_GENERAL)) {
                int subcat = desc->category;
                if (subcat >= 0 && subcat < 7) {
                    u8 base = table->offsets[subcat];
                    int idx = base + desc->sub_id;
                    if (idx < table->offsets[subcat + 1])
                        return (GeneralItemRecord *)(table->entries + 4 * idx);
                }
            }
            return 0;
        }
    }
    return 0;
}
