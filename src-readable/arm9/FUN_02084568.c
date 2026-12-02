// FUN_02084568 - readable. matched: src/arm9/FUN_02084568.c
/* Look up a weapon's 12-byte parameter record from item/wpnprm.rel. */
#include <psz_item.h>

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;

void *ItemParamDB_GetWeaponRecord(const ItemDesc *desc)
{
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        WeaponParamTable *table = db->slots[3].table;
        if (table) {
            if (Item_HasCategory(desc, ITEM_CAT_WEAPON)) {
                int idx = WeaponParamTable_FindIndex(table, desc);
                if (idx >= 0)
                    return table->entries + 12 * idx;
            }
            return 0;
        }
    }
    return 0;
}
