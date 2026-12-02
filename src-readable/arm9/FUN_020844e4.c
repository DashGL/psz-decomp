// FUN_020844e4 - readable. matched: src/arm9/FUN_020844e4.c
/* Look up the packed 4-bit attribute nibble for a weapon from wpnprm.rel. */
#include <psz_item.h>

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;

int ItemParamDB_GetWeaponNibble(const ItemDesc *desc)
{
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        WeaponParamTable *table = db->slots[3].table;
        if (table) {
            int idx = WeaponParamTable_FindIndex(table, desc);
            if (idx >= 0)
                return (table->nibble_flags[idx / 2] >> (4 * (idx % 2))) & 15;
            return -1;
        }
    }
    return -1;
}
