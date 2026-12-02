// FUN_02093b50 - readable. matched: src/arm9/FUN_02093b50.c
/* Lazily allocate and initialize the 2-slot global MsgTableMgr singleton. */
#include <psz_msg_ui.h>

void MsgTableMgr_Create(void)
{
    if (!g_MsgTableMgr) {
        MsgTableMgr *table_mgr = psz_new(sizeof(MsgTableMgr));

        if (table_mgr)
            table_mgr = MsgTableMgr_Ctor(table_mgr);
        g_MsgTableMgr = table_mgr;
    }
}
