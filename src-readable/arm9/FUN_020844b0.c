// FUN_020844b0 - readable. matched: src/arm9/FUN_020844b0.c
/* Shut down the item subsystem: destroy ItemParamDB and clear global flags. */
#include <psz_item.h>

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;

void ItemSystem_Shutdown(void)
{
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        if (db) {
            ItemParamDB_Dtor(db);
            psz_delete(db);
        }
        g_ItemSystem.param_db = 0;
    }
    g_ItemSystem.state08 = 0;
    g_ItemSystem.flag00 = 0;
    g_ItemSystem.flag02 = 0;
    g_ItemSystem.flag01 = 0;
    g_ItemSystem.state04 = 0;
}
