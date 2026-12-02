// FUN_02093b74 - readable. matched: src/arm9/FUN_02093b74.c
/* Clear both message table slots and free the global MsgTableMgr singleton. */
#include <psz_msg_ui.h>

void MsgTableMgr_Destroy(void)
{
    MsgTableMgr *table_mgr = g_MsgTableMgr;

    if (table_mgr) {
        if (table_mgr) {
            if (table_mgr) {
                MsgTableMgr_ClearSlots(table_mgr);
                psz_delete(table_mgr);
            }
            g_MsgTableMgr = 0;
        }
    }
}
