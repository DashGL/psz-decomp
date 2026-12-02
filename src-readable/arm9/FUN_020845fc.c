// FUN_020845fc - readable. matched: src/arm9/FUN_020845fc.c
/* Look up a slot unit's 9-byte parameter record from item/uniprm.rel. */
#include <psz_item.h>

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;

void *ItemParamDB_GetUnitRecord(const ItemDesc *desc)
{
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        UnitParamTable *table = db->slots[2].table;
        if (table) {
            if (Item_HasCategory(desc, ITEM_CAT_UNIT)) {
                int idx = desc->sub_id;
                if (idx < table->count)
                    return table->entries + 9 * idx;
            }
            return 0;
        }
    }
    return 0;
}
