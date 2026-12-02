// FUN_02093c1c - readable. matched: src/arm9/FUN_02093c1c.c
/* Look up a message entry by (group_id, entry_id) in MsgTableMgr slot slot_idx. */
#include <psz_msg_ui.h>

u32 MsgTableMgr_LookupEntry(int slot_idx, u32 group_id, u32 entry_id)
{
    MsgTable *table = MsgTableMgr_GetSlot(slot_idx);

    if (table)
        return MsgTable_LookupPair(table, group_id, entry_id);
    return 0;
}
