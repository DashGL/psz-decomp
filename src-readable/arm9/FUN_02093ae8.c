// FUN_02093ae8 - readable. matched: src/arm9/FUN_02093ae8.c
/* Reset MsgTable vtable and unload its registered message bank from MsgMgr. */
#include <psz_msg_ui.h>

MsgTable *MsgTable_Dtor(MsgTable *table)
{
    MsgMgr *msg_mgr;

    MsgTable_BindVtable(table);
    msg_mgr = MsgMgr_GetInstance();
    if (msg_mgr)
        MsgMgr_UnloadBank(msg_mgr, table->bank_id);
    return table;
}
