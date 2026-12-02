// FUN_02093c00 - readable. matched: src/arm9/FUN_02093c00.c
/* Return the MsgTable pointer for slot_idx (< 2), or NULL when unavailable. */
#include <psz_msg_ui.h>

MsgTable *MsgTableMgr_GetSlot(int slot_idx)
{
    if (slot_idx < MSG_TABLE_SLOT_COUNT) {
        MsgTableMgr *table_mgr = g_MsgTableMgr;

        if (table_mgr)
            return table_mgr->slots[slot_idx];
    }
    return 0;
}
